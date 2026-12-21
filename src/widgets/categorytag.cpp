#include "categorytag.h"
#include "categorycolors.h"
#include "categoryicons.h"

#include <QPainter>
#include <QPainterPath>

CategoryTag::CategoryTag(QWidget* parent)
    : QWidget(parent) {
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

namespace {
constexpr int IconSize = 12;
constexpr int IconGap = 4;
constexpr int Padding = 9;
} // namespace

void CategoryTag::setCategory(const QString& newName, const QString& newColor, const QString& newIcon) {
    name = newName;
    color = newColor;
    icon = newIcon;
    setAccessibleName(name);
    setAccessibleDescription(CategoryColors::label(color));   // "Teal", or "No colour"
    updateGeometry();
    update();
}

void CategoryTag::setTheme(bool forDark) {
    dark = forDark;
    update();
}

QFont CategoryTag::tagFont() const {
    QFont small = font();
    small.setPointSizeF(font().pointSizeF() * 0.9);
    return small;
}

QSize CategoryTag::sizeHint() const {
    return QSize(QFontMetrics(tagFont()).horizontalAdvance(name) + 2 * Padding + iconWidth(icon), 22);
}

int CategoryTag::iconWidth(const QString& icon) {
    return CategoryIcons::exists(icon) ? IconSize + IconGap : 0;
}

void CategoryTag::paintContent(QPainter& painter, const QRectF& tag, const QString& text, const QColor& color,
                               const QString& icon, qreal devicePixelRatio) {
    painter.setPen(color);
    if (!CategoryIcons::exists(icon)) {
        painter.drawText(tag, Qt::AlignCenter, text);
        return;
    }
    const qreal textWidth = painter.fontMetrics().horizontalAdvance(text);
    const qreal left = tag.center().x() - (IconSize + IconGap + textWidth) / 2;
    painter.drawPixmap(QPointF(qRound(left), qRound(tag.center().y() - IconSize / 2.0)),
                       CategoryIcons::pixmap(icon, color, IconSize, devicePixelRatio));
    painter.drawText(QRectF(left + IconSize + IconGap, tag.top(), tag.right() - (left + IconSize + IconGap), tag.height()),
                     Qt::AlignLeft | Qt::AlignVCenter, text);
}

void CategoryTag::paintEvent(QPaintEvent*) {
    const CategoryColors::Swatch swatch = dark ? CategoryColors::swatch(color, *dark) : CategoryColors::swatch(color);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    const QRectF pill = QRectF(rect()).adjusted(0, 1, 0, -1);
    QPainterPath path;
    path.addRoundedRect(pill, pill.height() / 2, pill.height() / 2);
    painter.fillPath(path, swatch.background);
    painter.setFont(tagFont());
    paintContent(painter, pill, name, swatch.text, icon, devicePixelRatioF());
}
