#include <QtTest>
#include <QAbstractItemView>
#include <QComboBox>
#include <QLabel>
#include <QPainter>
#include <QStyledItemDelegate>
#include <QMenu>
#include <QWidgetAction>

#include "theme.h"

// Every menu in the app looks like the period popup: rounded, with headings and red delete items
class TestMenus : public QObject {
    Q_OBJECT

private slots:
    void initTestCase() {
        Theme::applyTheme(Theme::Type::Light);
    }

    void everyMenuIsRoundedWithoutTheSystemFrame() {
        QMenu menu;
        menu.addAction("Open");
        menu.ensurePolished();
        QVERIFY(menu.testAttribute(Qt::WA_TranslucentBackground));
        QVERIFY(menu.windowFlags().testFlag(Qt::FramelessWindowHint));
        QVERIFY(menu.windowFlags().testFlag(Qt::NoDropShadowWindowHint));
        QVERIFY(menu.windowFlags().testFlag(Qt::Popup));              // Still a menu
        QVERIFY(qApp->styleSheet().contains(QRegularExpression("QMenu \\{[^}]*border-radius: 10px")));
    }

    void roomForTicksOnlyWhereThereAreTicks() {
        QMenu plain;
        plain.addAction("Open");
        plain.ensurePolished();
        QVERIFY(!plain.property("checks").toBool());

        QMenu ticked;
        ticked.addAction("Sort by name")->setCheckable(true);       // Before it's styled
        ticked.ensurePolished();
        QVERIFY(ticked.property("checks").toBool());

        // After: added, made checkable, and taken away again
        const int narrow = plain.sizeHint().width();
        QAction* later = plain.addAction("Sort by date");
        QVERIFY(!plain.property("checks").toBool());
        later->setCheckable(true);
        QVERIFY(plain.property("checks").toBool());
        // Styled again, with the room: as wide as one that had the tick from the start
        QMenu fromTheStart;
        fromTheStart.addAction("Open");
        fromTheStart.addAction("Sort by date")->setCheckable(true);
        fromTheStart.ensurePolished();
        QCOMPARE(plain.sizeHint().width(), fromTheStart.sizeHint().width());
        plain.removeAction(later);
        QVERIFY(!plain.property("checks").toBool());
        QCOMPARE(plain.sizeHint().width(), narrow);

        // Added already checkable
        auto* ticked2 = new QAction("Sort by name", &plain);
        ticked2->setCheckable(true);
        plain.addAction(ticked2);
        QVERIFY(plain.property("checks").toBool());
    }

    void aHeadingSaysWhatTheMenuIsAbout() {
        QMenu menu;
        QWidgetAction* heading = Theme::addMenuHeading(&menu, "Groceries & more");
        menu.addAction("Edit budget…");
        QCOMPARE(menu.actions().first(), heading);
        QVERIFY(!heading->isEnabled());                               // Not an item to choose
        auto* label = qobject_cast<QLabel*>(heading->defaultWidget());
        QVERIFY(label);
        QCOMPARE(label->objectName(), QString("menuHeading"));
        QCOMPARE(label->text(), QString("Groceries & more"));
        QCOMPARE(label->textFormat(), Qt::PlainText);                 // A name is shown as it is
        QVERIFY(label->font().pointSizeF() < menu.font().pointSizeF());
    }

    void aDropDownListLooksLikeAMenu() {
        QComboBox combo;
        combo.addItems({"Groceries", "Rent"});
        combo.insertSeparator(combo.count());
        combo.addItem("Money back");
        combo.show();
        QVERIFY(QTest::qWaitForWindowExposed(&combo));
        // Its rows drawn from the style sheet, and a second look changes nothing
        QAbstractItemDelegate* delegate = combo.itemDelegate();
        QVERIFY(dynamic_cast<QStyledItemDelegate*>(delegate));
        combo.style()->unpolish(&combo);
        combo.style()->polish(&combo);
        QEvent polish(QEvent::Polish);
        QApplication::sendEvent(&combo, &polish);
        QCOMPARE(combo.itemDelegate(), delegate);

        QApplication::setEffectEnabled(Qt::UI_General, true);           // As Windows has it
        QApplication::setEffectEnabled(Qt::UI_AnimateCombo, true);
        QVERIFY(QApplication::isEffectEnabled(Qt::UI_AnimateCombo));
        Theme::applyTheme(Theme::Type::Light);
        QVERIFY(!QApplication::isEffectEnabled(Qt::UI_AnimateCombo));   // Its copy would be black at the corners
        combo.showPopup();
        QWidget* window = combo.view()->window();
        QVERIFY(window != &combo);
        QVERIFY(window->testAttribute(Qt::WA_TranslucentBackground));
        QVERIFY(window->windowFlags().testFlag(Qt::FramelessWindowHint));
        QVERIFY(window->windowFlags().testFlag(Qt::NoDropShadowWindowHint));
        QVERIFY(window->windowFlags().testFlag(Qt::Popup));            // Still a drop-down
        QCOMPARE(qobject_cast<QFrame*>(window)->frameShape(), QFrame::NoFrame);   // No square frame behind the round one
        // Below the field, not over it: over it, the style paints a square panel behind the list
        QStyleOptionComboBox comboOption;
        comboOption.initFrom(&combo);
        comboOption.editable = false;
        QVERIFY(!combo.style()->styleHint(QStyle::SH_ComboBox_Popup, &comboOption, &combo));
        combo.hidePopup();
        QVERIFY(qApp->styleSheet().contains(QRegularExpression("QComboBox QAbstractItemView \\{[^}]*border-radius: 10px")));

        // The separator is a thin line, not an empty row
        QStyleOptionViewItem option;
        option.initFrom(combo.view());
        const QSize separator = delegate->sizeHint(option, combo.model()->index(2, 0));
        const QSize row = delegate->sizeHint(option, combo.model()->index(0, 0));
        QCOMPARE(separator.height(), 11);
        QVERIFY(row.height() > separator.height());
        QImage picture(100, 11, QImage::Format_ARGB32);
        picture.fill(Qt::transparent);
        QPainter painter(&picture);
        option.rect = picture.rect();
        delegate->paint(&painter, option, combo.model()->index(2, 0));
        painter.end();
        QVERIFY(picture.pixelColor(50, 5).alpha() > 0);                // The line, in the middle
        QCOMPARE(picture.pixelColor(50, 1).alpha(), 0);
        QCOMPARE(picture.pixelColor(1, 5).alpha(), 0);                 // Not to the edges
    }

    void aDeleteItemIsRed() {
        QMenu menu;
        menu.addAction("Edit account…");
        QAction* remove = menu.addAction("Delete account…");
        Theme::makeDanger(&menu, remove);
        QCOMPARE(menu.defaultAction(), remove);
        QVERIFY(qApp->styleSheet().contains(QRegularExpression("QMenu::item:default \\{[^}]*color: rgba\\(")));
    }
};

QTEST_MAIN(TestMenus)
#include "test_menus.moc"
