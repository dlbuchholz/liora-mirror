#ifndef STARTUPDATABASEDIALOG_H
#define STARTUPDATABASEDIALOG_H

#include <QDialog>
#include <functional>

class QLabel;
class QPushButton;

// When Liora can't open its database at start (a newer version updated it, say): what to open
// instead of quitting. The database that can't be opened stays as it is. Accepted once another one
// is open.
class StartupDatabaseDialog : public QDialog {
    Q_OBJECT

public:
    StartupDatabaseDialog(const QString& databasePath, const QString& problem, QWidget* parent = nullptr);

    // The file dialogs, replaceable for tests
    std::function<QString()> askDatabaseToOpen;
    std::function<QString()> askDatabaseToCreate;

private:
    QPushButton* addChoice(const QString& name, const QString& icon, const QString& title, const QString& detail);
    void opened(bool ok, const QString& error);

    QString databasePath;
    QLabel* statusLabel = nullptr;
};

#endif // STARTUPDATABASEDIALOG_H
