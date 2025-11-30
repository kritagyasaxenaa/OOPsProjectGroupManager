# Group Management System - Qt Widgets Application

This is a Qt Widgets-based GUI application for managing groups and tabs, converted from the original console-based C++ application.

## Features

- **User Login**: Enter your username to start managing your groups
- **Group Management**:
  - Create new groups
  - Remove existing groups
  - View all groups in a list
- **Tab Management**:
  - Create new tabs with name and URL
  - Remove tabs
  - Edit tab URLs
  - View all tabs in a selected group

## Building the Application

### Using CMake (Recommended)

```bash
mkdir build
cd build
cmake ..
make
./bin/GroupManagementSystem
```

### Using qmake

```bash
qmake GroupManager.pro
make
./GroupManagementSystem
```

## Requirements

- Qt6 (Core and Widgets modules)
- C++17 compatible compiler
- CMake 3.16+ (for CMake build) or qmake (for .pro build)

## Usage

1. Launch the application
2. Enter your username and click "Login"
3. Create groups using the left panel
4. Select a group to manage its tabs
5. Use the right panel to create, edit, or remove tabs

## UI Layout

- **Top Section**: Login area with username input
- **Left Panel**: Group management (list, create, remove)
- **Right Panel**: Tab management (list, create, edit, remove)

The application maintains the same data structure and logic as the original console application, but with a modern graphical interface.

