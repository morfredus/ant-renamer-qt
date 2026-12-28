#pragma once
#include <QDialog>
#include <QScreen>
#include <QStringList>

#include <memory>

#include "ren_files.h"

class QCheckBox;
class QFileSystemModel;
class QLineEdit;
class QListWidget;
class QTreeView;

struct AddChoice {
    bool files = true, folders = false, recursive = true, hidden = false;  // hidden: also hidden and system files
    ren::NameFilter name{};  // only the files whose name fits (empty: all); not remembered between additions
    bool any() const { return files || folders; }
};

// Opening size of a window, never larger than the screen (title bar and panel left out): its buttons stay reachable.
inline void resizeWithinScreen(QWidget* w, int width, int height) {
    w->resize(QSize(width, height).boundedTo(w->screen()->availableGeometry().size() - QSize(20, 60)));
}

// Version shown to the user; a pre-release also shows its build commit. The real version stays
// QApplication::applicationVersion().
QString displayVersion();

// Remembers the "what to add" choice in the options (not saved to disk).
void rememberAddChoice(const AddChoice& c);

// The "what to add" check boxes shared by the Add folders and Drag & drop dialogs.
struct AddChoiceBoxes {
    AddChoiceBoxes();
    AddChoice choice() const;
    bool validate(QWidget* parent) const;  // false (with a message) when the regular expression does not compile
    QCheckBox *files, *folders, *recursive, *hidden;
    QLineEdit* mask;         // "only files whose name matches": masks, or a regular expression with the box below
    QCheckBox* maskRegex;
    QWidget* maskRow;        // the line holding the three above, to put in the dialog's layout
};

// "Add folders": pick folders and what to take from them.
class AddFoldersDialog : public QDialog {
public:
    AddFoldersDialog(const QString& startFolder, QWidget* parent);
    QStringList folders() const;
    AddChoice choice() const;
    void accept() override;

private:
    bool portal_;  // Flatpak: folders come one by one from the portal picker
    QListWidget* view_ = nullptr;  // portal mode: the chosen folders
    QStringList folders_;
    QTreeView* tree_ = nullptr;  // normal mode: the file system tree
    QFileSystemModel* model_ = nullptr;
    QLineEdit* path_ = nullptr;
    AddChoiceBoxes boxes_;
};

// Shown when files are dropped on the list.
class DragDropDialog : public QDialog {
public:
    explicit DragDropDialog(QWidget* parent);
    AddChoice choice() const;
    bool dontAskAgain() const;
    void accept() override;

private:
    AddChoiceBoxes boxes_;
    QCheckBox* notAgain_;
};

// "Filter files": keep (or remove) the files of the list by name, date, time of the day and size.
class FilterDialog : public QDialog {
public:
    // `previous` and `keep` fill the fields again (to correct the last filter); removed > 0 adds the choice to put back the
    // files that the previous filter took out of the list before filtering.
    explicit FilterDialog(QWidget* parent, const ren::FileFilter& previous = {}, bool keep = true, int removed = 0);
    ~FilterDialog() override;
    ren::FileFilter filter() const;
    bool keepMatching() const;  // true: the files that match stay; false: they are removed
    bool putBack() const;       // put the files of the previous filter back before filtering
    bool clearRequested() const;  // the "Clear the filter" button: put every file back, filter nothing
    void accept() override;       // refuses a regular expression that does not compile

private:
    struct Ui;
    std::unique_ptr<Ui> ui_;
};

class OptionsDialog : public QDialog {
public:
    explicit OptionsDialog(QWidget* parent);
    ~OptionsDialog() override;
    void accept() override;

private:
    struct Ui;
    std::unique_ptr<Ui> ui_;
};

class AboutDialog : public QDialog {
public:
    explicit AboutDialog(QWidget* parent);
};
