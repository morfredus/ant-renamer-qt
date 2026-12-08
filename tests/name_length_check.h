// A new name the destination cannot hold (#88): the check says why, and a rename refuses it with a clear text.
// Included by test_core.cpp after CHECK_EQ and touch().
#include <QTemporaryDir>

static void nameLengthCheck() {
    const QString dir = QDir::tempPath() + u'/';  // any existing folder: the limit is the one of its file system
    auto reason = [&](const QString& name) { return nameTooLongReason(dir + name); };

    CHECK_EQ(reason(QString(254, u'a') + u".txt"_s).isEmpty() ? u"fits"_s : u"too long"_s, u"too long"_s);  // 258 bytes
    CHECK_EQ(reason(QString(251, u'a') + u".txt"_s).isEmpty() ? u"fits"_s : u"too long"_s, u"fits"_s);      // 255 bytes
    CHECK_EQ(reason(QString(252, u'a') + u".txt"_s).isEmpty() ? u"fits"_s : u"too long"_s, u"too long"_s);  // 256 bytes
#ifndef Q_OS_WIN
    // 3 bytes per character: 85 characters fit in 255 bytes, 86 do not (on Windows the limit counts characters, they all fit)
    CHECK_EQ(reason(QString(85, QChar(0x6F22))).isEmpty() ? u"fits"_s : u"too long"_s, u"fits"_s);
    CHECK_EQ(reason(QString(86, QChar(0x6F22))), u"name too long (258 bytes, limit 255)"_s);
#else
    CHECK_EQ(reason(QString(256, QChar(0x6F22))), u"name too long (256 characters, limit 255)"_s);
    CHECK_EQ(reason(QString(255, QChar(0x6F22))).isEmpty() ? u"fits"_s : u"too long"_s, u"fits"_s);
#endif

    // the rename says why instead of the system text, and leaves the file where it was
    QTemporaryDir td;
    const QString d = td.path() + u'/';
    touch(d + u"short.txt"_s);
    File f(d + u"short.txt"_s);
    const bool ok = f.rename(QString(300, u'a'));
    CHECK_EQ(ok ? u"renamed"_s : u"refused"_s, u"refused"_s);
    CHECK_EQ(f.status() == State::Error ? u"error"_s : u"other"_s, u"error"_s);
    CHECK_EQ(f.description().contains(u"name too long (300 bytes, limit"_s) || f.description().contains(u"name too long (300 characters, limit"_s)
                 ? u"clear"_s
                 : f.description(),
             u"clear"_s);
    CHECK_EQ(QFileInfo::exists(d + u"short.txt"_s) ? u"still there"_s : u"gone"_s, u"still there"_s);
}
