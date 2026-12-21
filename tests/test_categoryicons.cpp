#include <QtTest>
#include <QDir>
#include <QSvgRenderer>

#include "category.h"
#include "categoryicons.h"
#include "widgets/categorytag.h"

class TestCategoryIcons : public QObject {
    Q_OBJECT
private slots:
    void eightyFourIconsInSevenGroups() {
        const QList<CategoryIcons::Group> groups = CategoryIcons::groups();
        QCOMPARE(groups.size(), 7);
        QCOMPARE(groups[4].title, QString("Clubs and memberships"));
        QCOMPARE(groups[5].title, QString("Tech and servers"));
        QCOMPARE(groups.last().title, QString("Other"));
        QCOMPARE(groups[0].title, QString("Home and food"));
        QCOMPARE(groups[0].icons.first(), QString("shopping-cart"));
        const QStringList names = CategoryIcons::names();
        QCOMPARE(names.size(), 84);
        QCOMPARE(QSet<QString>(names.cbegin(), names.cend()).size(), 84);   // No icon twice
    }

    // Every listed icon is bundled and draws something, and every bundled one is listed
    void everyIconIsBundledAndListed() {
        for (const QString& name : CategoryIcons::names()) {
            QSvgRenderer renderer(":/icons/category/" + name + ".svg");
            QVERIFY2(renderer.isValid(), qPrintable(name));
            const QImage image = CategoryIcons::pixmap(name, Qt::red, 24, 1.0).toImage();
            bool drawn = false;
            for (int y = 0; y < image.height() && !drawn; ++y) {
                for (int x = 0; x < image.width() && !drawn; ++x) drawn = qAlpha(image.pixel(x, y)) > 0;
            }
            QVERIFY2(drawn, qPrintable(name));
        }
        const QStringList bundled = QDir(":/icons/category").entryList({"*.svg"});
        QCOMPARE(bundled.size(), CategoryIcons::names().size());
        for (const QString& file : bundled) {
            QVERIFY2(CategoryIcons::exists(file.chopped(4)), qPrintable(file));
        }
    }

    void iconsTakeTheGivenColour() {
        const QImage image = CategoryIcons::pixmap("home", QColor("#1D9E75"), 24, 1.0).toImage();
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                if (qAlpha(image.pixel(x, y)) == 255) QCOMPARE(QColor(image.pixel(x, y)).name(), QString("#1d9e75"));
            }
        }
    }

    void noOrAnUnknownIconDrawsNothing() {
        QVERIFY(!CategoryIcons::exists(""));
        QVERIFY(!CategoryIcons::exists("rocket"));     // From a newer Liora, say
        QVERIFY(CategoryIcons::pixmap("", Qt::red, 16, 1.0).isNull());
        QVERIFY(CategoryIcons::pixmap("rocket", Qt::red, 16, 1.0).isNull());
        QVERIFY(CategoryIcons::icon("rocket", Qt::red).isNull());
        QCOMPARE(CategoryIcons::label(""), QString("No icon"));
        QCOMPARE(CategoryIcons::label("rocket"), QString("No icon"));
        QCOMPARE(CategoryIcons::label("gas-station"), QString("Fuel"));
    }

    // The tag makes room for a known icon before the name, and for an unknown one none
    void tagsMakeRoomForTheIcon() {
        CategoryTag plain, withIcon, unknown;
        plain.setCategory("Groceries", "amber");
        withIcon.setCategory("Groceries", "amber", "shopping-cart");
        unknown.setCategory("Groceries", "amber", "rocket");
        QCOMPARE(withIcon.sizeHint().width(), plain.sizeHint().width() + CategoryTag::iconWidth("shopping-cart"));
        QVERIFY(CategoryTag::iconWidth("shopping-cart") > 0);
        QCOMPARE(unknown.sizeHint(), plain.sizeHint());
        QCOMPARE(unknown.iconName(), QString("rocket"));
    }

    void starterAndBuiltInCategoriesHaveDefaults() {
        QCOMPARE(CategoryIcons::defaultFor("Groceries"), QString("shopping-cart"));
        QCOMPARE(CategoryIcons::defaultFor("Salary"), QString("briefcase"));
        QCOMPARE(CategoryIcons::defaultFor(TransferCategory), QString("arrows-exchange"));
        QCOMPARE(CategoryIcons::defaultFor(InitialBalanceCategory), QString("flag"));
        QCOMPARE(CategoryIcons::defaultFor(BalanceCorrectionCategory), QString("adjustments-horizontal"));
        QCOMPARE(CategoryIcons::defaultFor("Holidays"), QString());
        for (const QString& name : {"Groceries", "Rent", "Utilities", "Entertainment", "Salary", "Bonus"}) {
            QVERIFY2(CategoryIcons::exists(CategoryIcons::defaultFor(name)), qPrintable(name));
        }
    }

    void suggestsAnIconFromTheName_data() {
        QTest::addColumn<QString>("name");
        QTest::addColumn<QString>("icon");
        QTest::newRow("English") << "Fuel" << "gas-station";
        QTest::newRow("German") << "Tanken" << "gas-station";
        QTest::newRow("any case") << "GROCERIES" << "shopping-cart";
        QTest::newRow("German compound") << "Lebensmitteleinkauf" << "shopping-cart";
        QTest::newRow("more specific first") << "Car insurance" << "shield-check";
        QTest::newRow("compound, more specific first") << "Autoversicherung" << "shield-check";
        QTest::newRow("short words whole only") << "Card fees" << "credit-card";
        QTest::newRow("short word as a word") << "My car" << "car";
        QTest::newRow("vet before doctor") << "Tierarzt" << "paw";
        QTest::newRow("transport isn't sport") << "Transport" << "bus";
        QTest::newRow("umlaut") << "Möbel" << "armchair";
        QTest::newRow("union") << "Gewerkschaft" << "speakerphone";
        QTest::newRow("club") << "Sportverein" << "users-group";
        QTest::newRow("association") << "Berufsverband" << "building-community";
        QTest::newRow("membership") << "Mitgliedsbeitrag" << "id-badge-2";
        QTest::newRow("church tax isn't tax") << "Kirchensteuer" << "building-church";
        QTest::newRow("server") << "Server und Hosting" << "server";
        QTest::newRow("cloud") << "iCloud" << "cloud";
        QTest::newRow("tv licence") << "Rundfunkbeitrag" << "device-tv";
        QTest::newRow("skating") << "Skateboarding" << "skateboard";
        QTest::newRow("ice skating isn't running") << "Eislaufen" << "skateboard";
        QTest::newRow("gym") << "Fitnessstudio" << "barbell";
        QTest::newRow("dentist before doctor") << "Zahnarzt" << "dental";
        QTest::newRow("fast food isn't groceries") << "Fast food" << "pizza";
        QTest::newRow("kindergarten isn't garden") << "Kindergarten" << "baby-carriage";
        QTest::newRow("garden") << "Garten" << "plant-2";
        QTest::newRow("EV charging isn't electricity") << "Ladestrom Wallbox" << "charging-pile";
        QTest::newRow("bakery") << "Bäckerei" << "cake";
        QTest::newRow("Deutschlandticket is transport") << "Deutschlandticket" << "bus";
        QTest::newRow("cash isn't a bar") << "Bargeld" << "cash";
        QTest::newRow("none fits") << "Miscellaneous" << "";
        QTest::newRow("empty") << "" << "";
        QTest::newRow("short word inside another") << "Scary" << "";
    }

    void suggestsAnIconFromTheName() {
        QFETCH(QString, name);
        QFETCH(QString, icon);
        QCOMPARE(CategoryIcons::suggest(name), icon);
    }

    void everySuggestionIsAnIcon() {
        for (const QString& name : {"Fuel", "Rent", "Steuer", "Netflix", "Bank", "Umbuchung", "Spende", "Kita"}) {
            QVERIFY2(CategoryIcons::exists(CategoryIcons::suggest(name)), qPrintable(name));
        }
    }
};

QTEST_MAIN(TestCategoryIcons)
#include "test_categoryicons.moc"
