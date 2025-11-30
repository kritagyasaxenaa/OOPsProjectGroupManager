#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QLabel>
#include <QMessageBox>
#include <QGroupBox>
#include <QTextEdit>
#include <QDir>
#include <map>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

// saari declarations hogi yahan
class GroupManage;

class Tab {
public:
    string url;
    string name;
};

class Group {
public:
    map<string, Tab> tabs;
    int size = 0;
    string groupName;

    void Newtab(string urL, string Name, string TabName);
    void Removetab(string TabName);
    void EdittabLink(string TabName, string urL);
    void Displaytabs();
};

class GroupManage {
public:
    string UserName;
    map<string, Group> Groups;
    int groupSize = 0;

    void NewGroup(string groupname);
    void RemoveGroup(string GroupName);
    void DisplayGroup();
    void NewTab(string groupname, string url, string TabName);
    void RemoveTab(string groupname, string TabName);
    void EditTab(string groupname, string url, string TabName);
    void DisplayTabs(string groupname);
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onLoginClicked();
    void onCreateGroupClicked();
    void onRemoveGroupClicked();
    void onDisplayGroupsClicked();
    void onCreateTabClicked();
    void onRemoveTabClicked();
    void onEditTabClicked();
    void onDisplayTabsClicked();
    void onGroupSelected();
    void onTabSelected();

private:
    void setupUI();
    void updateGroupList();
    void updateTabList();
    void showMessage(const QString &message, bool isError = false);
    void saveData();
    void loadData();
    string getStoragePath() const;
    
    // UI Components
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    
    // Login Section
    QGroupBox *loginGroup;
    QLineEdit *usernameInput;
    QPushButton *loginButton;
    
    // Main Content
    QGroupBox *mainContentGroup;
    QHBoxLayout *contentLayout;
    
    // Left Panel - Groups
    QVBoxLayout *leftPanel;
    QLabel *groupsLabel;
    QListWidget *groupsList;
    QLineEdit *groupNameInput;
    QPushButton *createGroupButton;
    QPushButton *removeGroupButton;
    QPushButton *displayGroupsButton;
    
    // Right Panel - Tabs
    QVBoxLayout *rightPanel;
    QLabel *tabsLabel;
    QListWidget *tabsList;
    QLineEdit *tabNameInput;
    QLineEdit *tabUrlInput;
    QPushButton *createTabButton;
    QPushButton *removeTabButton;
    QPushButton *editTabButton;
    QPushButton *displayTabsButton;
    
    // Data
    map<string, GroupManage> UserGroup;
    string currentUsername;
    string selectedGroup;
    string selectedTab;
};

#endif // MAINWINDOW_H

