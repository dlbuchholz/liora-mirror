#include "startupdatabasedialog.h"
#include "appname.h"
#include "applocale.h"
#include "db/backup.h"
#include "db/databasesession.h"
#include "icons.h"
#include "theme.h"

#include <QDialogButtonBox>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

StartupDatabaseDialog::StartupDatabaseDialog(const QString& path, const QString& problem, QWidget* parent)
    : QDialog(parent), databasePath(path) {
    setWindowTitle(APP_NAME);
    setMinimumWidth(520);

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(8);
    auto* title = new QLabel(tr("%1 can't open your database").arg(APP_NAME), this);
    title->setObjectName("startupTitle");
    QFont titleFont = title->font();
    titleFont.setPointSizeF(titleFont.pointSizeF() * 1.25);
    titleFont.setBold(true);
    title->setFont(titleFont);
    layout->addWidget(title);
    auto* intro = new QLabel(tr("%1\n\nOpen something else for now. %2 stays as it is.")
                                 .arg(problem, QFileInfo(path).fileName()), this);
    intro->setObjectName("startupProblem");
    intro->setWordWrap(true);
    intro->setForegroundRole(QPalette::PlaceholderText);
    layout->addWidget(intro);
    layout->addSpacing(8);

    // The backup the newer version saved before it updated the database, if this version can open it
    if (const std::optional<Backup::UsableBackup> usable = Backup::newestUsable(path)) {
        const Backup::Contents& contents = usable->contents;
        const QString holds = tr("%1, %2, %3")
                                  .arg(AppLocale::count(contents.users, tr("%1 user"), tr("%1 users")),
                                       AppLocale::count(contents.accounts, tr("%1 account"), tr("%1 accounts")),
                                       AppLocale::count(contents.transactions, tr("%1 transaction"), tr("%1 transactions")));
        auto* backup = addChoice("openBackupCopy", "restore", tr("Open the latest backup"),
                                 tr("%1 · %2. Opens a copy; what you did after it isn't in it.")
                                     .arg(AppLocale::date(usable->backup.when.date(), AppLocale::DateFormat::DayMonthYear) + ", "
                                              + usable->backup.when.time().toString("HH:mm"),
                                          holds));
        const QString backupPath = usable->backup.path;
        connect(backup, &QPushButton::clicked, this, [this, backupPath]() {
            QString error;
            const bool ok = DatabaseSession::openCopyOf(backupPath, databasePath, &error);
            opened(ok, error);
        });
    }
    auto* other = addChoice("openOtherDatabase", "database", tr("Open another database…"),
                            tr("A database file, or a backup you saved yourself"));
    connect(other, &QPushButton::clicked, this, [this]() {
        const QString chosen = askDatabaseToOpen();
        if (chosen.isEmpty()) return;
        QString error;
        const bool ok = DatabaseSession::open(chosen, &error);
        opened(ok, error);
    });
    auto* create = addChoice("createDatabase", "plus", tr("Start a new database…"), tr("Empty, in a file of its own"));
    connect(create, &QPushButton::clicked, this, [this]() {
        const QString chosen = askDatabaseToCreate();
        if (chosen.isEmpty()) return;
        QString error;
        const bool ok = DatabaseSession::create(chosen, &error);
        opened(ok, error);
    });

    statusLabel = new QLabel(this);
    statusLabel->setObjectName("startupStatus");
    statusLabel->setWordWrap(true);
    QPalette palette = statusLabel->palette();
    palette.setColor(QPalette::WindowText, Theme::colors().danger);
    statusLabel->setPalette(palette);
    statusLabel->hide();
    layout->addWidget(statusLabel);

    auto* buttons = new QDialogButtonBox(this);
    auto* quit = buttons->addButton(tr("Quit"), QDialogButtonBox::RejectRole);
    quit->setObjectName("startupQuit");
    quit->setAutoDefault(false);                     // A plain button: not the highlighted choice
    quit->setDefault(false);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addSpacing(8);
    layout->addWidget(buttons);

    const QString folder = QFileInfo(path).absolutePath();
    askDatabaseToOpen = [this, folder]() {
        return QFileDialog::getOpenFileName(this, tr("Open database"), folder,
                                            tr("%1 database (*.db);;All files (*)").arg(APP_NAME));
    };
    askDatabaseToCreate = [this, folder]() {
        return QFileDialog::getSaveFileName(this, tr("New database"), folder + "/budget.db",
                                            tr("%1 database (*.db)").arg(APP_NAME), nullptr, QFileDialog::DontConfirmOverwrite);
    };
}

// A whole-width button: an icon, a title and a line under it
QPushButton* StartupDatabaseDialog::addChoice(const QString& name, const QString& icon, const QString& title,
                                              const QString& detail) {
    auto* button = new QPushButton(this);
    button->setObjectName(name);
    button->setCursor(Qt::PointingHandCursor);
    button->setAutoDefault(false);
    button->setAccessibleName(title);
    button->setAccessibleDescription(detail);
    auto* row = new QHBoxLayout(button);
    row->setContentsMargins(12, 10, 12, 10);
    row->setSpacing(12);
    auto* iconLabel = new QLabel(button);
    iconLabel->setPixmap(Icons::tinted(icon, Theme::colors().accent, 20, devicePixelRatioF()));
    iconLabel->setAttribute(Qt::WA_TransparentForMouseEvents);
    row->addWidget(iconLabel, 0, Qt::AlignTop);
    auto* texts = new QVBoxLayout();
    texts->setSpacing(2);
    auto* titleLabel = new QLabel(title, button);
    QFont bold = titleLabel->font();
    bold.setBold(true);
    titleLabel->setFont(bold);
    auto* detailLabel = new QLabel(detail, button);
    detailLabel->setWordWrap(true);
    detailLabel->setForegroundRole(QPalette::PlaceholderText);
    for (QLabel* label : {titleLabel, detailLabel}) {
        label->setAttribute(Qt::WA_TransparentForMouseEvents);
        texts->addWidget(label);
    }
    row->addLayout(texts, 1);
    button->setMinimumHeight(row->sizeHint().height());
    button->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    button->setFixedHeight(qMax(56, row->sizeHint().height()));
    static_cast<QVBoxLayout*>(layout())->addWidget(button);
    return button;
}

void StartupDatabaseDialog::opened(bool ok, const QString& error) {
    if (ok) {
        accept();
        return;
    }
    statusLabel->setText(error);
    statusLabel->show();
}
