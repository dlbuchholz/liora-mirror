#ifndef CATEGORIESSETTINGS_H
#define CATEGORIESSETTINGS_H

#include <QWidget>
#include <functional>
#include <optional>
#include "category.h"

class CategoryTag;
class QButtonGroup;
class QComboBox;
class QFrame;
class QLabel;
class QLineEdit;
class QMenu;
class QPushButton;
class QToolButton;
class QVBoxLayout;

// Settings section listing the categories with their colour tags. A row opens an inline
// editor (name, type, colour, icon, merge, delete). Changes are saved right away.
class CategoriesSettings : public QWidget {
    Q_OBJECT

public:
    explicit CategoriesSettings(QWidget* parent = nullptr);

    void setUserId(int userId);                      // Shows and edits that user's list
    void reload();

    // Asks before merging or deleting (a message box; tests replace it)
    std::function<bool(const QString& title, const QString& text)> confirm;

signals:
    void categoriesChanged();

protected:
    void changeEvent(QEvent* event) override;

private:
    void rebuildList();
    void openEditor(int categoryId);                 // 0 = new category
    void closeEditor();
    void selectColor(const QString& color);
    QString selectedColor() const;
    void updatePreview(const QString& color);        // The preview tags in this colour, with the typed name and the icon
    void selectIcon(const QString& icon, bool byUser);   // byUser: no more suggestions from the name
    void updateIconButton();                         // Its icon in the chosen colour
    QColor iconTint() const;
    void save();
    void mergeInto(int intoId);
    void remove();
    void updateSwatches();
    const Category* category(int categoryId) const;

    QList<Category> categories;
    QHash<int, CategoryUsage> usage;
    int userId = -1;
    int editedId = -1;                               // -1 = editor closed, 0 = new category

    QLineEdit* searchEdit = nullptr;
    QPushButton* addButton = nullptr;
    QVBoxLayout* listLayout = nullptr;
    QLabel* emptyLabel = nullptr;

    // Inline editor, moved under the row it edits
    QFrame* editor = nullptr;
    QLineEdit* nameEdit = nullptr;
    QComboBox* typeCombo = nullptr;
    QButtonGroup* colorGroup = nullptr;
    QToolButton* iconButton = nullptr;
    QMenu* iconMenu = nullptr;
    QString chosenIcon;                              // Empty = no icon; kept as it is when this version doesn't know it
    bool iconChosenByUser = false;                   // New categories: suggest one from the name until then
    std::optional<QString> hoveredIcon;              // In the picker, previewed
    QList<CategoryTag*> previewTags;                 // Light theme, dark theme
    QLabel* usageLabel = nullptr;
    QLabel* errorLabel = nullptr;
    QToolButton* mergeButton = nullptr;
    QPushButton* deleteButton = nullptr;
};

#endif // CATEGORIESSETTINGS_H
