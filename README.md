# DiaryApp

**DiaryApp** is a desktop diary application built using **C++ and GTK4 (gtkmm 4.0)**. It allows users to:

- Add, view, edit, and delete diary entries.
- Maintain a simple **to-do list**.
- Secure access with a password (login system).

The project is structured in **modular C++ files** for clarity and maintainability.

---

## Features

1. **Login System**
   - Password-protected access.
   - Password can be reset if forgotten.

2. **Diary Management**
   - Add timestamped entries.
   - View entries in a scrollable text area.
   - Edit or delete existing entries.

3. **To-Do List**
   - Add tasks with checkboxes.
   - Mark tasks as completed.
   - Tasks are saved persistently in a file.

4. **Modular Code Structure**
   - `main.cpp` – Entry point.
   - `Utils.h/cpp` – Helper functions (read/save entries, timestamp).
   - `LoginWindow.h/cpp` – Login window and password management.
   - `DiaryMenuWindow.h/cpp` – Main diary interface.
   - `TodoListWindow.h/cpp` – To-do list window.

---

## Requirements

- **C++17 or higher**
- **GTK4 / gtkmm-4.0**
- **CMake or g++ for compilation** (instructions below)
- Windows / Linux / macOS compatible (with GTK4 installed)

---

## Compilation Instructions

1. **Clone the repository** or download the project folder.  
2. Open a **terminal / command prompt** in the project folder (`DiaryApp`).  
3. Compile the project using **g++**:

   ```bash
   g++ main.cpp Utils.cpp LoginWindow.cpp DiaryMenuWindow.cpp TodoListWindow.cpp -o DiaryApp.exe `pkg-config --cflags --libs gtkmm-4.0`
4.Run the application:
   ./DiaryApp.exe

   
File Structure:

DiaryApp/
│
├── main.cpp
├── Utils.h
├── Utils.cpp
├── LoginWindow.h
├── LoginWindow.cpp
├── DiaryMenuWindow.h
├── DiaryMenuWindow.cpp
├── TodoListWindow.h
├── TodoListWindow.cpp
├── diary.txt         # Diary entries storage
├── password.txt      # Password storage
├── todo.txt          # To-do list storage
└── README.md

Usage:

1.Run the app.

2.Login using the default password: 1234 (or the one you set).

3.Navigate through the Diary Menu:

  *Add Entry – write and save a new diary entry.

  *View Entries – see all diary entries with timestamps.

  *Edit Entry – modify existing entries.

  *Delete Entry – remove entries permanently.

  *Todo List – manage tasks (add, mark done, remove).
  

 Notes

*Files (diary.txt, password.txt, todo.txt) are automatically created in the project folder on first run.

*Make sure GTK4 / gtkmm-4.0 is installed and properly set in your system path.

*Tested on Windows 11 with MSYS2, compatible with Linux/macOS with GTK4 installed.

