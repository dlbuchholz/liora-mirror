#include "manual.h"

#include "appname.h"

#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QUrl>

namespace Manual {

QString fileName() {
    return QStringLiteral(APP_NAME "-Manual.pdf");
}

QStringList candidates(const QString& programDir) {
    const QDir dir(programDir);
    const QString name = fileName();
    return {
        QDir::cleanPath(dir.filePath("doc/" + name)),
        QDir::cleanPath(dir.filePath("../doc/" + name)),
        QDir::cleanPath(dir.filePath("../share/liora/" + name)),
    };
}

QString path(const QString& programDir) {
    const QString dir = programDir.isEmpty() ? QCoreApplication::applicationDirPath() : programDir;
    for (const QString& candidate : candidates(dir)) {
        if (QFileInfo(candidate).isFile()) return candidate;
    }
    return {};
}

bool isAvailable() {
    return !path().isEmpty();
}

bool open() {
    const QString file = path();
    if (file.isEmpty()) return false;
    return QDesktopServices::openUrl(QUrl::fromLocalFile(file));
}

} // namespace Manual
