#ifndef MANUAL_H
#define MANUAL_H

#include <QString>
#include <QStringList>

class QWidget;

// The user manual: a PDF the build makes from docs/manual (cmake/Manual.cmake) and installs with
// the program. Opened with F1, the sidebar's Help and Settings > About, in the system's PDF viewer.
// A build without Typst has none; then Help and the About button don't show.
namespace Manual {

// The file's name, "Liora-Manual.pdf"
QString fileName();

// Where the manual can be, relative to the folder the program is in, first match wins:
//   doc/            Windows, installed or unpacked; and a build folder (Ninja, Makefiles)
//   ../doc/         a build folder with a folder per configuration (Visual Studio: Debug/)
//   ../share/liora/ Linux, installed (/usr/bin, /usr/share/liora) and in the AppImage
QStringList candidates(const QString& programDir);

// The manual's path, or empty when there's none. Without programDir, the running program's folder.
QString path(const QString& programDir = QString());
bool isAvailable();

// Opens it in the system's PDF viewer. False if there's no manual or nothing could open it.
bool open();

} // namespace Manual

#endif // MANUAL_H
