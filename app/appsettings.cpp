#include "appsettings.h"

#include "ren_files.h"

#include <QApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QCheckBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFont>
#include <QLabel>
#include <QVBoxLayout>
#include <QStandardPaths>

using namespace Qt::StringLiterals;

AppOptions& appOptions() {
    static AppOptions o;
    return o;
}

// --- storage ---
static QString portableFile() {
    return QDir(QCoreApplication::applicationDirPath()).filePath(u"antrenamer-qt.ini"_s);
}

static QString profileFile() {
    // Developer aid (tests): a folder that replaces the user profile. APPDATA / XDG_* are not enough on Windows, where Qt asks the
    // system for the folder and ignores the environment: the tests of the command line were writing in the real profile.
    if (const QString dir = qEnvironmentVariable("ANTREN_PROFILE_DIR"); !dir.isEmpty()) {
        return QDir(dir).filePath(u"antrenamer-qt.ini"_s);
    }
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath(u"antrenamer-qt.ini"_s);
}

// The portable zip carries this empty marker instead of a settings file, so unzipping it over an existing copy never overwrites the
// user's settings. The settings file next to the program still turns portable mode on (older zips, PortableApps package).
static QString portableMarker() {
    return QDir(QCoreApplication::applicationDirPath()).filePath(u"antrenamer-qt.portable"_s);
}

bool isPortable() {
    return QFileInfo::exists(portableFile()) || QFileInfo::exists(portableMarker());
}

static const QString historyName = u"antrenamer-qt-history.json"_s;

bool canImportFromInstalled() {
    return isPortable() && QFileInfo::exists(profileFile());
}

// Brings the settings and history and/or the presets of the version installed on the system (its settings are in the user
// profile, the keys are known) into this portable copy. No search anywhere else: a previous portable copy keeps its file in its
// own folder, which is the one this copy runs from. Returns true when something was copied.
bool importFromInstalled(QWidget* parent) {
    if (!canImportFromInstalled()) {
        return false;
    }
    const auto tr = [](const char* s) { return QCoreApplication::translate("Ren", s); };
    QDialog dlg(parent);
    dlg.setWindowTitle(u"Ant Renamer Qt"_s);
    auto* l = new QVBoxLayout(&dlg);
    l->addWidget(new QLabel(tr("A version of Ant Renamer Qt is installed on this computer. Do you want to bring its data into this "
                               "portable copy?")));
    auto* opts = new QCheckBox(tr("Settings and history"));
    auto* presets = new QCheckBox(tr("My presets"));
    opts->setChecked(true);
    presets->setChecked(true);
    l->addWidget(opts);
    l->addWidget(presets);
    auto* bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    QObject::connect(bb, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    l->addWidget(bb);
    if (dlg.exec() != QDialog::Accepted || (!opts->isChecked() && !presets->isChecked())) {
        return false;
    }
    QSettings src(profileFile(), QSettings::IniFormat);
    QSettings dst(portableFile(), QSettings::IniFormat);
    for (const QString& k : src.allKeys()) {
        if (k.startsWith(u"presets/"_s) ? presets->isChecked() : opts->isChecked()) {
            dst.setValue(k, src.value(k));
        }
    }
    dst.sync();
    const QString hist = QFileInfo(profileFile()).absolutePath() + u'/' + historyName;
    if (opts->isChecked() && QFileInfo::exists(hist)) {
        QFile::copy(hist, QFileInfo(portableFile()).absolutePath() + u'/' + historyName);
    }
    return true;
}

// First start of a portable copy that has no settings yet (the zip carries only the marker): the question is asked once. Whatever
// the answer, the settings file is created with a flag, so the window does not come back; the Options dialog can redo it.
void offerSettingsImport() {
    if (QFileInfo::exists(portableFile()) || !QFileInfo::exists(portableMarker())) {
        return;
    }
    importFromInstalled(nullptr);
    QSettings s(portableFile(), QSettings::IniFormat);
    s.setValue(u"portable/importAsked"_s, true);
    s.sync();
}

QSettings appSettings() {
    const QString path = isPortable() ? portableFile() : profileFile();
    QDir().mkpath(QFileInfo(path).absolutePath());
    return QSettings(path, QSettings::IniFormat);
}

void backupSettingsForNewVersion() {
    QSettings s = appSettings();
    const QString version = QCoreApplication::applicationVersion();
    if (s.value(u"version"_s).toString() == version) {
        return;
    }
    const QString file = s.fileName();
    if (QFileInfo::exists(file)) {  // nothing to keep on a first start
        QFile::remove(file + u".bak"_s);
        if (!QFile::copy(file, file + u".bak"_s)) {
            return;  // the version is not recorded: tried again at the next start
        }
    }
    s.setValue(u"version"_s, version);
}

QString historyFile() {
    return QFileInfo(appSettings().fileName()).absolutePath() + u'/' + historyName;
}

bool setPortable(bool on) {
    if (on == isPortable()) {
        return true;
    }
    const QString from = on ? profileFile() : portableFile();
    const QString to = on ? portableFile() : profileFile();
    {
        QSettings src = appSettings();
        src.sync();
        QDir().mkpath(QFileInfo(to).absolutePath());
        QSettings dst(to, QSettings::IniFormat);
        for (const QString& k : src.allKeys()) {
            dst.setValue(k, src.value(k));
        }
        dst.sync();
        if (dst.status() != QSettings::NoError || !QFileInfo::exists(to)) {
            return false;
        }
    }
    const QString histFrom = QFileInfo(from).absolutePath() + u'/' + historyName;
    const QString histTo = QFileInfo(to).absolutePath() + u'/' + historyName;
    if (QFileInfo::exists(histFrom)) {  // the history follows the settings; losing it is not worth failing the switch
        QFile::remove(histTo);
        QFile::rename(histFrom, histTo);
    }
    // The old file (and the zip's marker) decide the mode while they exist: if one cannot be removed the switch did not happen.
    if (!on) {
        QFile::remove(portableMarker());
    }
    return (QFile::remove(from) || !QFileInfo::exists(from)) && isPortable() == on;
}

// --- options ---
// clang-format off
#define KEYS(X)     X(realtime) X(resizeCols) X(fileIcons) X(forceFont) X(fontName) X(fontSize) X(iconSet) X(historyMax)     X(autoComplete) X(dragNoAsk) X(launchFile) X(addHidden) X(naturalSort) X(undoButton) X(newUi)     X(pageLayout) X(theme) X(checkUpdates) X(checkPrereleases) X(lastUpdateCheck) X(addFiles) X(addFolders)     X(recursive) X(forceDir) X(detectAbsDir) X(folderExt) X(renameSidecar) X(numberDuplicates) X(copy) X(genLog)     X(dstRelativeToFile) X(startSwitch) X(finishSwitch) X(startClearLog) X(finishClearFiles)     X(finishClearBatch) X(shortenNames) X(startMinimized) X(minimizeToTray) X(closeToTray) X(saveLog) X(saveLogAppend) X(saveLogFile)
// clang-format on

void AppOptions::load() {
    QSettings s = appSettings();
    // First start (no settings file, or an empty one for portable mode): modern layout, single screen in bands, written now so
    // it stays the choice. Existing settings keep their layout. The installer's two update-check keys do not count as settings.
    QStringList keys = s.allKeys();
    keys.removeAll(u"options/checkUpdates"_s);
    keys.removeAll(u"options/checkPrereleases"_s);
    keys.removeAll(u"portable/importAsked"_s);
    keys.removeAll(u"version"_s);
    if (keys.isEmpty()) {
        newUi = true;
        pageLayout = 1;
        s.setValue(QStringLiteral("options/newUi"), newUi);
        s.setValue(QStringLiteral("options/pageLayout"), pageLayout);
        s.sync();
    }
#define LOAD(k) k = s.value(QStringLiteral("options/" #k), k).value<decltype(k)>();
    KEYS(LOAD)
#undef LOAD
    // Settings saved before the "Modern" set existed carry iconSet=0 without anyone choosing it: it takes the new default once.
    // Another explicit choice (Windows XP, XP Large) is kept.
    if (!s.contains(QStringLiteral("options/iconSetChosen")) && iconSet == 0) {
        iconSet = kDefaultIconSet;
    }
    // values read from an INI file are never trusted: an index out of range would reach the interface as is
    iconSet = qBound(0, iconSet, iconSetCount() - 1);
    historyMax = qBound(1, historyMax, 200);
    fontSize = qBound(6, fontSize, 32);
    startSwitch = qBound(-1, startSwitch, 2);
    finishSwitch = qBound(-1, finishSwitch, 2);
    pageLayout = qBound(0, pageLayout, 2);
    applyToCore();
}

void AppOptions::save() const {
    QSettings s = appSettings();
#define SAVE(k) s.setValue(QStringLiteral("options/" #k), k);
    KEYS(SAVE)
#undef SAVE
    s.setValue(QStringLiteral("options/iconSetChosen"), true);
}

void AppOptions::applyToCore() const {
    ren::Options& o = ren::options();
    o.forceDir = forceDir;
    o.detectAbsDir = detectAbsDir;
    o.folderExt = folderExt;
    o.renameSidecar = renameSidecar;
    o.numberDuplicates = numberDuplicates;
    o.shortenNames = shortenNames;
    o.copy = copy;
    o.dstRelativeToFile = dstRelativeToFile;
}

void AppOptions::applyFont() const {
    static const QFont original = QApplication::font();
    if (forceFont && !fontName.isEmpty()) {
        QApplication::setFont(QFont(fontName, fontSize));
    } else {
        QApplication::setFont(original);
    }
}
