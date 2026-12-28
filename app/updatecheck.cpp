#include "updatecheck.h"

#include "ren_update.h"

#include "appsettings.h"
#include "dialogs.h"
#include "lngtranslator.h"

#include <QCoreApplication>
#include <QDialog>
#include <QLabel>
#include <QProcessEnvironment>
#include <QPushButton>
#include <QRegularExpression>
#include <QSysInfo>
#include <QTextBrowser>
#include <QVBoxLayout>
#include <QDesktopServices>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>

using namespace Qt::StringLiterals;

// Release text is English, "---", French: keeps the half in the interface language, cut before the downloads list.
static QString releaseNotesText(QString body) {
    body.replace(u"\r\n"_s, u"\n"_s);
    const QStringList halves = body.split(u"\n---"_s);
    const QString t = (halves.size() > 1 && helpLanguageCode() == u"fr"_s ? halves[1] : halves[0]).trimmed();
    static const QRegularExpression downloads(uR"(\n###\s+(Downloads|Téléchargements)\b)"_s);
    const auto m = downloads.match(t);
    return m.hasMatch() ? t.left(m.capturedStart()).trimmed() : t;
}

// Which file of a release suits the installation that runs now ("" = unknown: only the release page is offered).
static QString installKind() {
#ifdef Q_OS_WIN
    return isPortable() ? u"win-portable"_s : u"win-setup"_s;
#elif defined(Q_OS_LINUX)
    if (!QProcessEnvironment::systemEnvironment().value(u"APPIMAGE"_s).isEmpty()) {
        return u"linux-appimage"_s;
    }
    const QString cpu = QSysInfo::currentCpuArchitecture();
    return cpu == u"x86_64"_s ? u"linux-deb-amd64"_s : cpu == u"arm64"_s ? u"linux-deb-arm64"_s : QString();
#else
    return {};
#endif
}

void reportUpdate(QWidget* parent, bool ok, const QString& version, const QString& url, const QString& notes, const QString& error,
                  bool manual, const QString& download) {
    auto tr = [](const char* s) { return QCoreApplication::translate("UpdateCheck", s); };
    const QString title = tr("Update check");
    if (!ok) {
        if (manual) {
            QMessageBox::warning(parent, title, tr("Could not check for updates: %1").arg(error));
        }
    } else if (version.isEmpty()) {
        if (manual) {
            QMessageBox::information(parent, title, tr("This version is up to date."));
        }
    } else {
        // LRI...PDI: in a right-to-left sentence, "3.6.1-beta.1" keeps its order.
        auto isolated = [](const QString& v) -> QString { return QChar(0x2066) + v + QChar(0x2069); };
        QDialog dlg(parent);
        dlg.setWindowTitle(title);
        resizeWithinScreen(&dlg, 560, 460);
        auto* v = new QVBoxLayout(&dlg);
        v->addWidget(new QLabel(tr("A new version is available: %1 (you have %2).")
                                    .arg(isolated(version), isolated(QCoreApplication::applicationVersion()))));
        const QString text = releaseNotesText(notes);
        if (!text.isEmpty()) {
            v->addWidget(new QLabel(tr("What changes:")));
            auto* box = new QTextBrowser;
            box->setOpenExternalLinks(true);
            box->setMarkdown(text);
            v->addWidget(box, 1);
        }
        // A plain row, not a QDialogButtonBox: the same order on every system (mirrored in a right-to-left interface).
        auto* row = new QHBoxLayout;
        row->addStretch();
        auto* see = new QPushButton(tr("View release"));
        see->setDefault(true);
        QObject::connect(see, &QPushButton::clicked, &dlg, [&dlg, url] {
            QDesktopServices::openUrl(QUrl(url));
            dlg.accept();
        });
        row->addWidget(see);
        if (!download.isEmpty()) {
            auto* dl = new QPushButton(tr("Download for this computer"));
            QObject::connect(dl, &QPushButton::clicked, &dlg, [&dlg, download] {
                QDesktopServices::openUrl(QUrl(download));
                dlg.accept();
            });
            row->addWidget(dl);
        }
        auto* later = new QPushButton(tr("Later"));
        QObject::connect(later, &QPushButton::clicked, &dlg, &QDialog::reject);
        row->addWidget(later);
        v->addLayout(row);
        dlg.exec();
    }
}

UpdateChecker::UpdateChecker(QObject* parent) : QObject(parent), net_(new QNetworkAccessManager(this)) {}

void UpdateChecker::check(bool includePrereleases) {
    QNetworkRequest req(QUrl(u"https://api.github.com/repos/%1/releases?per_page=20"_s.arg(QString::fromLatin1(kReleasesRepo))));
    req.setRawHeader("Accept", "application/vnd.github+json");
    req.setHeader(QNetworkRequest::UserAgentHeader, u"AntRenamerQt/%1"_s.arg(QCoreApplication::applicationVersion()));
    req.setTransferTimeout(10000);
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    QNetworkReply* reply = net_->get(req);
    connect(reply, &QNetworkReply::finished, this, [this, reply, includePrereleases] {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            emit finished(false, {}, {}, {}, reply->errorString(), {});
            return;
        }
        const auto r = ren::newerRelease(reply->readAll(), QCoreApplication::applicationVersion(), includePrereleases);
        emit finished(true, r ? r->version : QString(), r ? r->url : QString(), r ? r->notes : QString(), {},
                      r ? ren::pickAsset(r->assets, installKind()) : QString());
    });
}
