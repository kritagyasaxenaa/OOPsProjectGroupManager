#include "mainwindow.h"
#include <QMessageBox>
#include <QListWidgetItem>
#include <QDir>
#include <QStandardPaths>
#include <QDebug>
#include <fstream>
#include <sstream>
#include <iostream>

// GroupManage class methods
void GroupManage::NewGroup(string groupname) {
    if (Groups.find(groupname) != Groups.end()) {
        return;
    }
    Group temp;
    Groups.insert({groupname, temp});
    Groups[groupname].groupName = groupname;
    groupSize++;
}

void GroupManage::RemoveGroup(string GroupName) {
    if (Groups.find(GroupName) == Groups.end()) {
        return;
    }
    Groups.erase(GroupName);
    groupSize--;
}

void GroupManage::DisplayGroup() {
    //Ui ka part hai
}

void GroupManage::NewTab(string groupname, string url, string TabName) {
    if (Groups.find(groupname) == Groups.end()) {
        return;
    }
    Groups[groupname].Newtab(url, TabName, TabName);
}

void GroupManage::RemoveTab(string groupname, string TabName) {
    if (Groups.find(groupname) == Groups.end()) {
        return;
    }
    Groups[groupname].Removetab(TabName);
}

void GroupManage::EditTab(string groupname, string url, string TabName) {
    if (Groups.find(groupname) == Groups.end()) {
        return;
    }
    Groups[groupname].EdittabLink(TabName, url);
}

void GroupManage::DisplayTabs(string groupname) {
    //UI
}

// Group class methods
void Group::Newtab(string urL, string Name, string TabName) {
    if (tabs.find(TabName) != tabs.end()) {
        return;
    }
    Tab temp;
    tabs.insert({TabName, temp});
    tabs[TabName].name = Name;
    tabs[TabName].url = urL;
    size++;
}

void Group::Removetab(string TabName) {
    if (tabs.find(TabName) == tabs.end()) {
        return;
    }
    tabs.erase(TabName);
    size--;
}

void Group::EdittabLink(string TabName, string urL) {
    if (tabs.find(TabName) == tabs.end()) {
        return;
    }
    tabs[TabName].url = urL;
}

void Group::Displaytabs() {
    //UI
}

// MainWindow implementation
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    loadData(); // Load saved data on startup
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    mainLayout = new QVBoxLayout(centralWidget);
    
    // Login Section
    loginGroup = new QGroupBox("Login", this);
    QHBoxLayout *loginLayout = new QHBoxLayout(loginGroup);
    loginLayout->addWidget(new QLabel("Username:"));
    usernameInput = new QLineEdit(this);
    usernameInput->setPlaceholderText("Enter your name");
    loginLayout->addWidget(usernameInput);
    loginButton = new QPushButton("Login", this);
    loginLayout->addWidget(loginButton);
    loginLayout->addStretch();
    
    mainLayout->addWidget(loginGroup);
    
    // Main Content Section
    mainContentGroup = new QGroupBox("Group & Tab Management", this);
    contentLayout = new QHBoxLayout(mainContentGroup);
    
    // Left Panel - Groups
    leftPanel = new QVBoxLayout();
    groupsLabel = new QLabel("Groups:", this);
    leftPanel->addWidget(groupsLabel);
    
    groupsList = new QListWidget(this);
    groupsList->setMinimumWidth(200);
    leftPanel->addWidget(groupsList);
    
    groupNameInput = new QLineEdit(this);
    groupNameInput->setPlaceholderText("Group name");
    leftPanel->addWidget(groupNameInput);
    
    createGroupButton = new QPushButton("Create Group", this);
    leftPanel->addWidget(createGroupButton);
    
    removeGroupButton = new QPushButton("Remove Group", this);
    leftPanel->addWidget(removeGroupButton);
    
    displayGroupsButton = new QPushButton("Refresh Groups", this);
    leftPanel->addWidget(displayGroupsButton);
    
    leftPanel->addStretch();
    contentLayout->addLayout(leftPanel);
    
    // Right Panel - Tabs
    rightPanel = new QVBoxLayout();
    tabsLabel = new QLabel("Tabs:", this);
    rightPanel->addWidget(tabsLabel);
    
    tabsList = new QListWidget(this);
    tabsList->setMinimumWidth(200);
    rightPanel->addWidget(tabsList);
    
    tabNameInput = new QLineEdit(this);
    tabNameInput->setPlaceholderText("Tab name");
    rightPanel->addWidget(tabNameInput);
    
    tabUrlInput = new QLineEdit(this);
    tabUrlInput->setPlaceholderText("URL");
    rightPanel->addWidget(tabUrlInput);
    
    createTabButton = new QPushButton("Create Tab", this);
    rightPanel->addWidget(createTabButton);
    
    removeTabButton = new QPushButton("Remove Tab", this);
    rightPanel->addWidget(removeTabButton);
    
    editTabButton = new QPushButton("Edit Tab URL", this);
    rightPanel->addWidget(editTabButton);
    
    displayTabsButton = new QPushButton("Refresh Tabs", this);
    rightPanel->addWidget(displayTabsButton);
    
    rightPanel->addStretch();
    contentLayout->addLayout(rightPanel);
    
    mainLayout->addWidget(mainContentGroup);
    
    // Initially disable main content
    mainContentGroup->setEnabled(false);
    
    // Connect signals
    connect(loginButton, &QPushButton::clicked, this, &MainWindow::onLoginClicked);
    connect(createGroupButton, &QPushButton::clicked, this, &MainWindow::onCreateGroupClicked);
    connect(removeGroupButton, &QPushButton::clicked, this, &MainWindow::onRemoveGroupClicked);
    connect(displayGroupsButton, &QPushButton::clicked, this, &MainWindow::onDisplayGroupsClicked);
    connect(createTabButton, &QPushButton::clicked, this, &MainWindow::onCreateTabClicked);
    connect(removeTabButton, &QPushButton::clicked, this, &MainWindow::onRemoveTabClicked);
    connect(editTabButton, &QPushButton::clicked, this, &MainWindow::onEditTabClicked);
    connect(displayTabsButton, &QPushButton::clicked, this, &MainWindow::onDisplayTabsClicked);
    connect(groupsList, &QListWidget::itemSelectionChanged, this, &MainWindow::onGroupSelected);
    connect(tabsList, &QListWidget::itemSelectionChanged, this, &MainWindow::onTabSelected);
    
    setWindowTitle("Group Management System");
    resize(800, 600);
}

void MainWindow::onLoginClicked()
{
    QString username = usernameInput->text().trimmed();
    if (username.isEmpty()) {
        showMessage("Please enter a username", true);
        return;
    }
    
    currentUsername = username.toStdString();
    
    // Create user if doesn't exist
    if (UserGroup.find(currentUsername) == UserGroup.end()) {
        GroupManage temp;
        temp.UserName = currentUsername;
        UserGroup.insert({currentUsername, temp});
        saveData(); // Save new user to persistent storage
    }
    
    mainContentGroup->setEnabled(true);
    usernameInput->setEnabled(false);
    loginButton->setEnabled(false);
    
    updateGroupList();
    showMessage("Logged in as: " + username);
}

void MainWindow::onCreateGroupClicked()
{
    QString groupname = groupNameInput->text().trimmed();
    if (groupname.isEmpty()) {
        showMessage("Please enter a group name", true);
        return;
    }
    
    string groupName = groupname.toStdString();
    if (UserGroup[currentUsername].Groups.find(groupName) != UserGroup[currentUsername].Groups.end()) {
        showMessage("Group already exists. Try again.", true);
        return;
    }
    
    UserGroup[currentUsername].NewGroup(groupName);
    groupNameInput->clear();
    updateGroupList();
    saveData(); // Save to persistent storage
    showMessage("Group created successfully: " + groupname);
}

void MainWindow::onRemoveGroupClicked()
{
    if (groupsList->currentItem() == nullptr) {
        showMessage("Please select a group to remove", true);
        return;
    }
    
    QString groupname = groupsList->currentItem()->text();
    string groupName = groupname.toStdString();
    
    if (UserGroup[currentUsername].Groups.find(groupName) == UserGroup[currentUsername].Groups.end()) {
        showMessage("Group does not exist. Try again.", true);
        return;
    }
    
    UserGroup[currentUsername].RemoveGroup(groupName);
    selectedGroup.clear();
    updateGroupList();
    updateTabList();
    saveData(); // Save to persistent storage
    showMessage("Group removed: " + groupname);
}

void MainWindow::onDisplayGroupsClicked()
{
    updateGroupList();
}

void MainWindow::onCreateTabClicked()
{
    if (selectedGroup.empty()) {
        showMessage("Please select a group first", true);
        return;
    }
    
    QString tabname = tabNameInput->text().trimmed();
    QString url = tabUrlInput->text().trimmed();
    
    if (tabname.isEmpty() || url.isEmpty()) {
        showMessage("Please enter both tab name and URL", true);
        return;
    }
    
    string tabName = tabname.toStdString();
    string tabUrl = url.toStdString();
    
    if (UserGroup[currentUsername].Groups[selectedGroup].tabs.find(tabName) != 
        UserGroup[currentUsername].Groups[selectedGroup].tabs.end()) {
        showMessage("Tab already exists. Try again.", true);
        return;
    }
    
    UserGroup[currentUsername].NewTab(selectedGroup, tabUrl, tabName);
    tabNameInput->clear();
    tabUrlInput->clear();
    updateTabList();
    saveData(); // Save to persistent storage
    showMessage("Tab created successfully: " + tabname);
}

void MainWindow::onRemoveTabClicked()
{
    if (selectedGroup.empty()) {
        showMessage("Please select a group first", true);
        return;
    }
    
    if (tabsList->currentItem() == nullptr) {
        showMessage("Please select a tab to remove", true);
        return;
    }
    
    QString tabname = tabsList->currentItem()->text();
    string tabName = tabname.toStdString();
    
    if (UserGroup[currentUsername].Groups[selectedGroup].tabs.find(tabName) == 
        UserGroup[currentUsername].Groups[selectedGroup].tabs.end()) {
        showMessage("Tab does not exist. Try again.", true);
        return;
    }
    
    UserGroup[currentUsername].RemoveTab(selectedGroup, tabName);
    selectedTab.clear();
    updateTabList();
    saveData(); // Save to persistent storage
    showMessage("Tab removed: " + tabname);
}

void MainWindow::onEditTabClicked()
{
    if (selectedGroup.empty()) {
        showMessage("Please select a group first", true);
        return;
    }
    
    if (tabsList->currentItem() == nullptr) {
        showMessage("Please select a tab to edit", true);
        return;
    }
    
    QString url = tabUrlInput->text().trimmed();
    if (url.isEmpty()) {
        showMessage("Please enter a new URL", true);
        return;
    }
    
    QString tabname = tabsList->currentItem()->text();
    string tabName = tabname.toStdString();
    string tabUrl = url.toStdString();
    
    if (UserGroup[currentUsername].Groups[selectedGroup].tabs.find(tabName) == 
        UserGroup[currentUsername].Groups[selectedGroup].tabs.end()) {
        showMessage("Tab does not exist. Try again.", true);
        return;
    }
    
    UserGroup[currentUsername].EditTab(selectedGroup, tabUrl, tabName);
    tabUrlInput->clear();
    updateTabList();
    saveData(); // Save to persistent storage
    showMessage("Tab URL updated: " + tabname);
}

void MainWindow::onDisplayTabsClicked()
{
    if (selectedGroup.empty()) {
        showMessage("Please select a group first", true);
        return;
    }
    updateTabList();
}

void MainWindow::onGroupSelected()
{
    if (groupsList->currentItem() != nullptr) {
        selectedGroup = groupsList->currentItem()->text().toStdString();
        updateTabList();
    }
}

void MainWindow::onTabSelected()
{
    if (tabsList->currentItem() != nullptr) {
        selectedTab = tabsList->currentItem()->text().toStdString();
        if (!selectedGroup.empty() && 
            UserGroup[currentUsername].Groups[selectedGroup].tabs.find(selectedTab) != 
            UserGroup[currentUsername].Groups[selectedGroup].tabs.end()) {
            tabUrlInput->setText(QString::fromStdString(
                UserGroup[currentUsername].Groups[selectedGroup].tabs[selectedTab].url));
        }
    }
}

void MainWindow::updateGroupList()
{
    groupsList->clear();
    if (UserGroup.find(currentUsername) != UserGroup.end()) {
        for (auto it = UserGroup[currentUsername].Groups.begin(); 
             it != UserGroup[currentUsername].Groups.end(); ++it) {
            groupsList->addItem(QString::fromStdString(it->first));
        }
    }
}

void MainWindow::updateTabList()
{
    tabsList->clear();
    if (!selectedGroup.empty() && 
        UserGroup[currentUsername].Groups.find(selectedGroup) != UserGroup[currentUsername].Groups.end()) {
        Group &group = UserGroup[currentUsername].Groups[selectedGroup];
        if (group.size < 1) {
            return;
        }
        for (auto it = group.tabs.begin(); it != group.tabs.end(); ++it) {
            QString itemText = QString::fromStdString(it->first);
            tabsList->addItem(itemText);
        }
    }
}

void MainWindow::showMessage(const QString &message, bool isError)
{
    if (isError) {
        QMessageBox::warning(this, "Error", message);
    } else {
        QMessageBox::information(this, "Information", message);
    }
}

string MainWindow::getStoragePath() const
{
    // Use application data directory for storing the data file
    QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir;
    if (!dir.exists(dataDir)) {
        dir.mkpath(dataDir);
    }
    return (dataDir + "/group_management_data.txt").toStdString();
}

void MainWindow::saveData()
{
    ofstream file("Data.txt",ios::out);
    if (!file.is_open()) {
        qDebug() << "Failed to open file for writing:" << QString::fromStdString(getStoragePath());
        return;
    }
    
    for (const auto &userPair : UserGroup) {
        const GroupManage &user = userPair.second;
        // USER:username
        file << "USER:" << user.UserName << "\n";

        for (const auto &groupPair : user.Groups) {
            const Group &group = groupPair.second;
            //GROUP:groupname
            file << "GROUP:" << group.groupName << "\n";
            

            for (const auto &tabPair : group.tabs) {
                const Tab &tab = tabPair.second;
                // TAB:tabname:url
                file << "TAB:" << tabPair.first << ":" << tab.url << "\n";
            }
        }
    }
    
    file.close();
    qDebug() << "Data saved successfully to:" << QString::fromStdString("Data.txt");
}

void MainWindow::loadData()
{
    ifstream file("Data.txt",ios::in);
    if (!file.is_open()) {
        qDebug() << "No saved data file found. Starting with empty data.";
        return;
    }
    
    // Clear existing data
    UserGroup.clear();
    
    string line;
    string currentUser;
    string currentGroup;
    GroupManage* currentUserPtr = nullptr;
    Group* currentGroupPtr = nullptr;
    
    while (getline(file, line)) {
        if (line.empty()) continue; //aage badho
        // USER: dhundho
        if (line.find("USER:") == 0) {
            currentUser = line.substr(5); // "USER:" ke aage ka lelo
            if (UserGroup.find(currentUser) == UserGroup.end()) { // User already loaded nahi hai
                GroupManage user;
                user.UserName = currentUser;
                UserGroup[currentUser] = user; //Group aur Group Manage ka object bana diya
            }
            currentUserPtr = &UserGroup[currentUser];
            currentGroupPtr = nullptr;
            currentGroup.clear();
        }
        // GROUP: dhundho
         if (line.find("GROUP:") == 0) {
            if (currentUserPtr == nullptr) continue;
            currentGroup = line.substr(6); //GROUP: ke aage ka substring lelo
            if (currentUserPtr->Groups.find(currentGroup) == currentUserPtr->Groups.end()) {    //Group already loaded nahi hai
                Group group;
                group.groupName = currentGroup;
                currentUserPtr->Groups[currentGroup] = group;
                currentUserPtr->groupSize++;
            }
            currentGroupPtr = &currentUserPtr->Groups[currentGroup];
        }
        //TAB: dhundho
        if (line.find("TAB:") == 0) {
            if (currentGroupPtr == nullptr) continue;
            string tabData = line.substr(4); // TAB ke aage ka pehle ek string mein store karlo
            size_t colonPos = tabData.find(':');    //colon dhundhna hai
            if (colonPos != string::npos) {
                string tabName = tabData.substr(0, colonPos);
                string tabUrl = tabData.substr(colonPos + 1);
                
                Tab tab;
                tab.name = tabName;
                tab.url = tabUrl;
                currentGroupPtr->tabs[tabName] = tab;
                currentGroupPtr->size++;
            }
        }
    }
    
    file.close();
    qDebug() << "Data loaded successfully from:" << QString::fromStdString("Data.txt");
}

