#include "categoryicons.h"
#include "category.h"
#include "categorycolors.h"
#include "icons.h"

#include <QApplication>
#include <QCoreApplication>
#include <QPalette>
#include <QHash>
#include <QRegularExpression>

namespace CategoryIcons {

namespace {

struct Entry {
    const char* name;
    const char* label;                               // English; translated in "CategoryIcons"
};

struct GroupEntry {
    const char* title;
    QList<Entry> icons;
};

// Stored by name, so the order can change. Each file's Tabler name is in assets/icons/README.md.
const QList<GroupEntry>& table() {
    static const QList<GroupEntry> list = {
        {QT_TRANSLATE_NOOP("CategoryIcons", "Home and food"), {
            {"shopping-cart", QT_TRANSLATE_NOOP("CategoryIcons", "Groceries")},
            {"tools-kitchen-2", QT_TRANSLATE_NOOP("CategoryIcons", "Eating out")},
            {"coffee", QT_TRANSLATE_NOOP("CategoryIcons", "Coffee")},
            {"home", QT_TRANSLATE_NOOP("CategoryIcons", "Home")},
            {"bolt", QT_TRANSLATE_NOOP("CategoryIcons", "Electricity")},
            {"droplet", QT_TRANSLATE_NOOP("CategoryIcons", "Water")},
            {"flame", QT_TRANSLATE_NOOP("CategoryIcons", "Heating")},
            {"wifi", QT_TRANSLATE_NOOP("CategoryIcons", "Internet")},
            {"device-mobile", QT_TRANSLATE_NOOP("CategoryIcons", "Phone")},
            {"armchair", QT_TRANSLATE_NOOP("CategoryIcons", "Furniture")},
            {"pizza", QT_TRANSLATE_NOOP("CategoryIcons", "Fast food")},
            {"glass-full", QT_TRANSLATE_NOOP("CategoryIcons", "Drinks")},
            {"cake", QT_TRANSLATE_NOOP("CategoryIcons", "Bakery")},
            {"tool", QT_TRANSLATE_NOOP("CategoryIcons", "Repairs")},
            {"hammer", QT_TRANSLATE_NOOP("CategoryIcons", "DIY")},
            {"plant-2", QT_TRANSLATE_NOOP("CategoryIcons", "Garden")},
            {"trash", QT_TRANSLATE_NOOP("CategoryIcons", "Waste")},
            {"package", QT_TRANSLATE_NOOP("CategoryIcons", "Parcels")},
            {"truck", QT_TRANSLATE_NOOP("CategoryIcons", "Moving")},
        }},
        {QT_TRANSLATE_NOOP("CategoryIcons", "Transport"), {
            {"car", QT_TRANSLATE_NOOP("CategoryIcons", "Car")},
            {"gas-station", QT_TRANSLATE_NOOP("CategoryIcons", "Fuel")},
            {"bus", QT_TRANSLATE_NOOP("CategoryIcons", "Public transport")},
            {"train", QT_TRANSLATE_NOOP("CategoryIcons", "Train")},
            {"plane", QT_TRANSLATE_NOOP("CategoryIcons", "Travel")},
            {"bike", QT_TRANSLATE_NOOP("CategoryIcons", "Bike")},
            {"parking", QT_TRANSLATE_NOOP("CategoryIcons", "Parking")},
            {"motorbike", QT_TRANSLATE_NOOP("CategoryIcons", "Motorbike")},
            {"scooter", QT_TRANSLATE_NOOP("CategoryIcons", "Scooter")},
            {"charging-pile", QT_TRANSLATE_NOOP("CategoryIcons", "EV charging")},
        }},
        {QT_TRANSLATE_NOOP("CategoryIcons", "Life and leisure"), {
            {"stethoscope", QT_TRANSLATE_NOOP("CategoryIcons", "Health")},
            {"pill", QT_TRANSLATE_NOOP("CategoryIcons", "Pharmacy")},
            {"shirt", QT_TRANSLATE_NOOP("CategoryIcons", "Clothes")},
            {"scissors", QT_TRANSLATE_NOOP("CategoryIcons", "Haircut")},
            {"paw", QT_TRANSLATE_NOOP("CategoryIcons", "Pets")},
            {"baby-carriage", QT_TRANSLATE_NOOP("CategoryIcons", "Children")},
            {"school", QT_TRANSLATE_NOOP("CategoryIcons", "Education")},
            {"book", QT_TRANSLATE_NOOP("CategoryIcons", "Books")},
            {"gift", QT_TRANSLATE_NOOP("CategoryIcons", "Gifts")},
            {"movie", QT_TRANSLATE_NOOP("CategoryIcons", "Entertainment")},
            {"music", QT_TRANSLATE_NOOP("CategoryIcons", "Music")},
            {"ball-football", QT_TRANSLATE_NOOP("CategoryIcons", "Sport")},
            {"beach", QT_TRANSLATE_NOOP("CategoryIcons", "Holiday")},
            {"heart", QT_TRANSLATE_NOOP("CategoryIcons", "Donations")},
            {"skateboard", QT_TRANSLATE_NOOP("CategoryIcons", "Skating")},
            {"swimming", QT_TRANSLATE_NOOP("CategoryIcons", "Swimming")},
            {"run", QT_TRANSLATE_NOOP("CategoryIcons", "Running")},
            {"barbell", QT_TRANSLATE_NOOP("CategoryIcons", "Gym")},
            {"device-gamepad-2", QT_TRANSLATE_NOOP("CategoryIcons", "Gaming")},
            {"ticket", QT_TRANSLATE_NOOP("CategoryIcons", "Tickets")},
            {"camera", QT_TRANSLATE_NOOP("CategoryIcons", "Photography")},
            {"palette", QT_TRANSLATE_NOOP("CategoryIcons", "Hobbies")},
            {"tent", QT_TRANSLATE_NOOP("CategoryIcons", "Camping")},
            {"christmas-tree", QT_TRANSLATE_NOOP("CategoryIcons", "Christmas")},
            {"dental", QT_TRANSLATE_NOOP("CategoryIcons", "Dentist")},
            {"eyeglass", QT_TRANSLATE_NOOP("CategoryIcons", "Glasses")},
            {"smoking", QT_TRANSLATE_NOOP("CategoryIcons", "Smoking")},
            {"gavel", QT_TRANSLATE_NOOP("CategoryIcons", "Legal")},
        }},
        {QT_TRANSLATE_NOOP("CategoryIcons", "Money and work"), {
            {"briefcase", QT_TRANSLATE_NOOP("CategoryIcons", "Salary")},
            {"award", QT_TRANSLATE_NOOP("CategoryIcons", "Bonus")},
            {"cash", QT_TRANSLATE_NOOP("CategoryIcons", "Cash")},
            {"credit-card", QT_TRANSLATE_NOOP("CategoryIcons", "Card")},
            {"receipt", QT_TRANSLATE_NOOP("CategoryIcons", "Bills")},
            {"receipt-tax", QT_TRANSLATE_NOOP("CategoryIcons", "Taxes")},
            {"shield-check", QT_TRANSLATE_NOOP("CategoryIcons", "Insurance")},
            {"pig-money", QT_TRANSLATE_NOOP("CategoryIcons", "Savings")},
            {"trending-up", QT_TRANSLATE_NOOP("CategoryIcons", "Investments")},
            {"building-bank", QT_TRANSLATE_NOOP("CategoryIcons", "Bank")},
            {"repeat", QT_TRANSLATE_NOOP("CategoryIcons", "Subscriptions")},
        }},
        {QT_TRANSLATE_NOOP("CategoryIcons", "Clubs and memberships"), {
            {"users-group", QT_TRANSLATE_NOOP("CategoryIcons", "Club")},
            {"building-community", QT_TRANSLATE_NOOP("CategoryIcons", "Association")},
            {"speakerphone", QT_TRANSLATE_NOOP("CategoryIcons", "Union")},
            {"id-badge-2", QT_TRANSLATE_NOOP("CategoryIcons", "Membership")},
            {"building-church", QT_TRANSLATE_NOOP("CategoryIcons", "Church")},
        }},
        {QT_TRANSLATE_NOOP("CategoryIcons", "Tech and servers"), {
            {"server", QT_TRANSLATE_NOOP("CategoryIcons", "Server")},
            {"cloud", QT_TRANSLATE_NOOP("CategoryIcons", "Cloud")},
            {"world-www", QT_TRANSLATE_NOOP("CategoryIcons", "Domain and hosting")},
            {"code", QT_TRANSLATE_NOOP("CategoryIcons", "Software")},
            {"device-desktop", QT_TRANSLATE_NOOP("CategoryIcons", "Computer")},
            {"cpu", QT_TRANSLATE_NOOP("CategoryIcons", "Hardware")},
            {"device-tv", QT_TRANSLATE_NOOP("CategoryIcons", "TV")},
        }},
        {QT_TRANSLATE_NOOP("CategoryIcons", "Other"), {
            {"arrows-exchange", QT_TRANSLATE_NOOP("CategoryIcons", "Transfer")},
            {"flag", QT_TRANSLATE_NOOP("CategoryIcons", "Start")},
            {"adjustments-horizontal", QT_TRANSLATE_NOOP("CategoryIcons", "Adjustment")},
            {"tag", QT_TRANSLATE_NOOP("CategoryIcons", "Tag")},
        }},
    };
    return list;
}

const QHash<QString, const char*>& labels() {
    static const QHash<QString, const char*> hash = [] {
        QHash<QString, const char*> result;
        for (const GroupEntry& group : table()) {
            for (const Entry& entry : group.icons) result.insert(entry.name, entry.label);
        }
        return result;
    }();
    return hash;
}

// Words that suggest an icon, most specific first: "Car insurance" is insurance, not car. Keywords
// of five letters or more match anywhere, also inside German compounds ("Autoversicherung");
// shorter ones only as a whole word, so "car" doesn't match "card". Lower case.
const QList<QPair<QStringList, const char*>>& keywords() {
    static const QList<QPair<QStringList, const char*>> list = {
        {{"insurance", "versicherung"}, "shield-check"},
        {{"kirchensteuer", "kirche", "church"}, "building-church"},
        {{"tax", "taxes", "steuer"}, "receipt-tax"},
        {{"credit card", "kreditkarte", "card", "fees", "gebühr", "gebuehr"}, "credit-card"},
        {{"tierarzt", "vet", "pet", "pets", "haustier", "tier", "tiere", "dog", "hund", "cat", "katze"}, "paw"},
        {{"saving", "savings", "sparen", "spar", "rücklage", "ruecklage", "notgroschen"}, "pig-money"},
        {{"invest", "stock", "stocks", "aktie", "etf", "dividend", "depot", "zinsen", "interest", "krypto", "crypto"}, "trending-up"},
        {{"rundfunk", "fernseh", "television", "gez", "tv"}, "device-tv"},
        {{"gewerkschaft", "union", "ver.di", "ig metall"}, "speakerphone"},
        {{"verein", "vereine", "club", "clubs"}, "users-group"},
        {{"verband", "verbände", "verbaende", "association", "kammer"}, "building-community"},
        {{"mitglied", "membership", "member"}, "id-badge-2"},
        {{"website", "webseite", "homepage", "domain"}, "world-www"},
        {{"server", "hosting", "vps"}, "server"},
        {{"cloud", "dropbox", "onedrive", "backup"}, "cloud"},
        {{"software", "lizenz", "license", "licence", "apps"}, "code"},
        {{"diy", "baumarkt", "heimwerk", "renovierung", "renovation", "hardware store"}, "hammer"},
        {{"computer", "laptop", "pc", "elektronik", "electronics"}, "device-desktop"},
        {{"hardware", "technik", "tech"}, "cpu"},
        {{"gaming", "games", "game", "spiele", "videospiele", "playstation", "xbox", "nintendo", "steam"}, "device-gamepad-2"},
        {{"subscription", "abonnement", "abo", "abos", "streaming", "netflix", "spotify"}, "repeat"},
        {{"fast food", "fastfood", "pizza", "burger", "döner", "doener", "imbiss", "mcdonald"}, "pizza"},
        {{"groceries", "grocery", "supermarket", "supermarkt", "lebensmittel", "einkauf", "food"}, "shopping-cart"},
        {{"drinks", "getränke", "getraenke", "bar", "kneipe", "pub", "bier", "beer", "wein", "wine", "alkohol", "alcohol"}, "glass-full"},
        {{"restaurant", "eating out", "essen gehen", "takeaway", "lieferdienst", "lunch", "dinner", "mittagessen",
          "mensa", "kantine"}, "tools-kitchen-2"},
        {{"coffee", "kaffee", "cafe", "café"}, "coffee"},
        {{"rent", "miete", "mortgage", "hypothek", "housing", "wohnung", "wohnen", "home", "haus"}, "home"},
        {{"charging", "ladestation", "ladesäule", "ladesaeule", "wallbox", "elektroauto", "e-auto"}, "charging-pile"},
        {{"electric", "strom", "energy", "energie", "utilities", "nebenkosten"}, "bolt"},
        {{"water", "wasser"}, "droplet"},
        {{"heating", "heizung", "gas"}, "flame"},
        {{"internet", "wifi", "broadband", "dsl"}, "wifi"},
        {{"phone", "handy", "mobile", "telefon", "mobilfunk"}, "device-mobile"},
        {{"child", "children", "kindergarten", "kinder", "kind", "kids", "baby", "kita", "daycare"}, "baby-carriage"},
        {{"repair", "repairs", "reparatur", "werkstatt", "handwerker", "wartung", "maintenance"}, "tool"},
        {{"garden", "garten", "pflanzen", "plants", "blumen", "flowers"}, "plant-2"},
        {{"waste", "müll", "muell", "müllabfuhr", "muellabfuhr", "abfall", "rubbish", "garbage", "trash"}, "trash"},
        {{"parcel", "parcels", "paket", "pakete", "porto", "post", "shipping", "versand", "amazon", "online shopping"}, "package"},
        {{"moving", "umzug", "removal", "spedition"}, "truck"},
        {{"furniture", "möbel", "moebel", "household", "haushalt"}, "armchair"},
        {{"fuel", "petrol", "tanken", "benzin", "diesel", "tankstelle"}, "gas-station"},
        {{"parking", "parken", "parkhaus"}, "parking"},
        {{"motorbike", "motorcycle", "motorrad", "moped"}, "motorbike"},
        {{"scooter", "roller"}, "scooter"},
        {{"car", "cars", "auto", "kfz"}, "car"},
        {{"public transport", "transport", "nahverkehr", "öpnv", "oepnv", "bus", "tram", "metro", "u-bahn", "deutschlandticket"}, "bus"},
        {{"ticket", "tickets", "event", "events", "festival", "theater", "theatre", "eintritt"}, "ticket"},
        {{"train", "bahn", "zug", "railway"}, "train"},
        {{"flight", "flug", "flüge", "fluege", "travel", "reise", "reisen"}, "plane"},
        {{"bike", "bicycle", "fahrrad", "rad"}, "bike"},
        {{"dentist", "zahnarzt", "zahn", "zähne", "zaehne", "dental", "kieferorthop"}, "dental"},
        {{"glasses", "brille", "optiker", "optician", "kontaktlinsen", "contact lenses"}, "eyeglass"},
        {{"pharmacy", "apotheke", "medicine", "medikament"}, "pill"},
        {{"health", "doctor", "arzt", "ärzte", "aerzte", "gesundheit", "medical"}, "stethoscope"},
        {{"clothes", "clothing", "kleidung", "fashion", "mode", "shoes", "schuhe"}, "shirt"},
        {{"haircut", "hairdresser", "friseur", "frisör", "beauty", "kosmetik"}, "scissors"},
        {{"school", "schule", "education", "bildung", "university", "uni", "studium", "tuition", "course", "kurs"}, "school"},
        {{"book", "books", "bücher", "buecher", "buch"}, "book"},
        {{"gift", "gifts", "geschenk", "present", "presents"}, "gift"},
        {{"christmas", "weihnacht", "xmas", "advent"}, "christmas-tree"},
        {{"bakery", "bäckerei", "baeckerei", "bäcker", "baecker", "cake", "kuchen", "party", "feier", "birthday", "geburtstag"}, "cake"},
        {{"entertainment", "unterhaltung", "movie", "movies", "kino", "cinema", "freizeit", "leisure"}, "movie"},
        {{"photo", "photos", "foto", "fotos", "fotografie", "photography", "kamera", "camera"}, "camera"},
        {{"hobby", "hobbies", "art", "kunst", "basteln", "crafts"}, "palette"},
        {{"camping", "zelt", "tent"}, "tent"},
        {{"smoking", "rauchen", "zigaretten", "cigarettes", "tabak", "tobacco", "vape"}, "smoking"},
        {{"legal", "lawyer", "anwalt", "gericht", "court", "notar", "notary"}, "gavel"},
        {{"music", "musik", "concert", "konzert"}, "music"},
        {{"skate", "skating", "skateboard", "inline", "eislauf", "schlittschuh"}, "skateboard"},
        {{"swimming", "swim", "schwimm", "hallenbad", "freibad", "pool"}, "swimming"},
        {{"running", "laufen", "joggen", "jogging", "marathon", "run"}, "run"},
        {{"gym", "fitness", "workout", "crossfit"}, "barbell"},
        {{"sport", "sports"}, "ball-football"},
        {{"holiday", "holidays", "urlaub", "vacation", "ferien"}, "beach"},
        {{"donation", "spende", "charity"}, "heart"},
        {{"salary", "gehalt", "lohn", "wage", "wages", "income", "einkommen", "job", "paycheck"}, "briefcase"},
        {{"bonus", "prämie", "praemie"}, "award"},
        {{"cash", "bargeld", "atm"}, "cash"},
        {{"bill", "bills", "rechnung", "rechnungen"}, "receipt"},
        {{"bank"}, "building-bank"},
        {{"transfer", "umbuchung", "übertrag"}, "arrows-exchange"},
    };
    return list;
}

} // namespace

QList<Group> groups() {
    QList<Group> result;
    for (const GroupEntry& entry : table()) {
        Group group{QCoreApplication::translate("CategoryIcons", entry.title), {}};
        for (const Entry& icon : entry.icons) group.icons << icon.name;
        result << group;
    }
    return result;
}

QStringList names() {
    QStringList result;
    for (const GroupEntry& group : table()) {
        for (const Entry& icon : group.icons) result << icon.name;
    }
    return result;
}

bool exists(const QString& name) {
    return labels().contains(name);
}

QString label(const QString& name) {
    if (name.isEmpty() || !exists(name)) return QCoreApplication::translate("CategoryIcons", "No icon");
    return QCoreApplication::translate("CategoryIcons", labels().value(name));
}

QPixmap pixmap(const QString& name, const QColor& color, int size, qreal devicePixelRatio) {
    if (!exists(name)) return QPixmap();
    return Icons::tinted("category/" + name, color, size, devicePixelRatio);
}

QIcon icon(const QString& name, const QColor& color, int size) {
    if (!exists(name)) return QIcon();
    return Icons::icon("category/" + name, color, size);
}

QIcon forCategory(const QString& name, const QString& colorName, int size) {
    if (!exists(name)) {
        QPixmap blank(size, size);
        blank.fill(Qt::transparent);
        return QIcon(blank);
    }
    const QColor tint = colorName.isEmpty() ? QApplication::palette().color(QPalette::Text)
                                            : CategoryColors::swatch(colorName).solid;
    return icon(name, tint, size);
}

QString defaultFor(const QString& englishName) {
    static const QHash<QString, QString> defaults = {
        {"Groceries", "shopping-cart"},
        {"Rent", "home"},
        {"Utilities", "bolt"},
        {"Entertainment", "movie"},
        {"Salary", "briefcase"},
        {"Bonus", "award"},
        {TransferCategory, "arrows-exchange"},
        {InitialBalanceCategory, "flag"},
        {BalanceCorrectionCategory, "adjustments-horizontal"},
    };
    return defaults.value(englishName);
}

QString suggest(const QString& categoryName) {
    const QString name = categoryName.toLower().simplified();
    if (name.isEmpty()) return {};
    static const QRegularExpression notALetter("[^\\p{L}\\p{N}]+");
    const QStringList words = name.split(notALetter, Qt::SkipEmptyParts);
    for (const auto& [keys, icon] : keywords()) {
        for (const QString& key : keys) {
            const bool matches = key.size() >= 5 || key.contains(' ') ? name.contains(key) : words.contains(key);
            if (matches) return icon;
        }
    }
    return {};
}

} // namespace CategoryIcons
