#ifndef CATEGORYTAG_H
#define CATEGORYTAG_H

#include <QWidget>

class QPainter;
#include <optional>

// A category's rounded tag in its colour, with its icon before the name, as the transaction list shows it
class CategoryTag : public QWidget {
public:
    explicit CategoryTag(QWidget* parent = nullptr);

    void setCategory(const QString& name, const QString& color, const QString& icon = QString());   // Icon: see CategoryIcons
    void setTheme(bool dark);                        // Always drawn for this theme, for previews
    QString text() const { return name; }
    QString colorName() const { return color; }
    QString iconName() const { return icon; }        // As set, also when it's one this version doesn't know
    QSize sizeHint() const override;

    // For lists that paint tags themselves: the room the icon takes before the name (none without
    // one), and the icon and name centred in the tag, in the tag's text colour
    static int iconWidth(const QString& icon);
    static void paintContent(QPainter& painter, const QRectF& tag, const QString& text, const QColor& color,
                             const QString& icon, qreal devicePixelRatio);
    QSize minimumSizeHint() const override { return sizeHint(); }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QFont tagFont() const;

    QString name;
    QString color;
    QString icon;
    std::optional<bool> dark;                        // Unset: the active theme
};

#endif // CATEGORYTAG_H
