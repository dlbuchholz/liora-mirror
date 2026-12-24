#include <QtTest>
#include <QTemporaryDir>

#include "appname.h"
#include "manual.h"

// Where Liora looks for its manual (src/manual.h), in folders laid out like each kind of install
class TestManual : public QObject {
    Q_OBJECT

    static void touch(const QString& path) {
        QVERIFY(QDir().mkpath(QFileInfo(path).absolutePath()));
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("%PDF-1.7\n");
    }

private slots:
    void theFileIsNamedAfterTheProgram() {
        QCOMPARE(Manual::fileName(), QString(APP_NAME) + "-Manual.pdf");
    }

    void noManualMeansNoPath() {
        QTemporaryDir root;
        QVERIFY(root.isValid());
        QVERIFY(QDir(root.path()).mkpath("bin"));
        QCOMPARE(Manual::path(root.filePath("bin")), QString());
    }

    // Windows, installed or unpacked: doc\ next to Liora.exe; also a Ninja build folder
    void findsItInDocNextToTheProgram() {
        QTemporaryDir root;
        touch(root.filePath("doc/" + Manual::fileName()));
        QCOMPARE(Manual::path(root.path()), QDir::cleanPath(root.filePath("doc/" + Manual::fileName())));
    }

    // A Visual Studio build folder: the program in Debug\, the manual in doc\ beside it
    void findsItBesideAConfigurationFolder() {
        QTemporaryDir root;
        QVERIFY(QDir(root.path()).mkpath("Debug"));
        touch(root.filePath("doc/" + Manual::fileName()));
        QCOMPARE(Manual::path(root.filePath("Debug")), QDir::cleanPath(root.filePath("doc/" + Manual::fileName())));
    }

    // Linux, installed or in the AppImage: bin/ and share/liora/ side by side
    void findsItInShareOnLinux() {
        QTemporaryDir root;
        QVERIFY(QDir(root.path()).mkpath("bin"));
        touch(root.filePath("share/liora/" + Manual::fileName()));
        QCOMPARE(Manual::path(root.filePath("bin")), QDir::cleanPath(root.filePath("share/liora/" + Manual::fileName())));
    }

    void aFolderWithTheNameIsntAManual() {
        QTemporaryDir root;
        QVERIFY(QDir(root.path()).mkpath("doc/" + Manual::fileName()));
        QCOMPARE(Manual::path(root.path()), QString());
    }
};

QTEST_MAIN(TestManual)
#include "test_manual.moc"
