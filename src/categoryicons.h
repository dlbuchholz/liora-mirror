#ifndef CATEGORYICONS_H
#define CATEGORYICONS_H

#include <QColor>
#include <QIcon>
#include <QList>
#include <QPixmap>
#include <QString>
#include <QStringList>

// The icons categories can pick from: assets/icons/category, bundled as :/icons/category/<name>.svg.
// Categories store the name ("shopping-cart"); an empty or unknown name (from a newer Liora with
// more icons) means no icon.
namespace CategoryIcons {

struct Group {
    QString title;                                   // Translated
    QStringList icons;
};

QList<Group> groups();                               // In picker order
QStringList names();                                 // Every icon, in picker order
bool exists(const QString& name);
QString label(const QString& name);                  // "Groceries", or "No icon" for an empty name

// The icon in the given colour, or a null pixmap when there's no such icon
QPixmap pixmap(const QString& name, const QColor& color, int size, qreal devicePixelRatio);
QIcon icon(const QString& name, const QColor& color, int size = 16);   // Null icon when there's none
// A category's icon for drop-down lists and menus: in its colour (see CategoryColors), in the text
// colour without one. A category without an icon gets an empty one, so the names stay in line.
QIcon forCategory(const QString& name, const QString& colorName, int size = 16);

// The icon a starter or built-in category starts with: by its English name (the "starter" column,
// or the built-in category's name). Empty for any other.
QString defaultFor(const QString& englishName);
// An icon that fits a category's name, in English or German ("Fuel", "Tanken"); empty if none fits
QString suggest(const QString& categoryName);

} // namespace CategoryIcons

#endif // CATEGORYICONS_H
