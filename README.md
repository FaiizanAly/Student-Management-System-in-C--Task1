# Student Management System

A console-based **Student Management System** built in C++ using Object-Oriented Programming and file handling.

---

## Project Purpose

This project allows users to manage student records through a simple menu-driven console interface. All records are permanently stored in a text file and remain available after the program restarts.

---

## Features

| # | Feature             | Description                                      |
|---|---------------------|--------------------------------------------------|
| 1 | **Add Student**     | Add a new student with ID, Name, Age, and Course |
| 2 | **Update Student**  | Modify the Name, Age, and Course of a student    |
| 3 | **Delete Student**  | Remove a student record by ID (with confirmation)|
| 4 | **Display All**     | View all saved student records                   |
| 5 | **Exit**            | Exit the program (records are auto-saved)        |

---

## Student Information Stored

- Student ID *(unique, positive integer)*
- Student Name
- Age
- Course

---

## Folder Structure

```
StudentManagementSystem/
├── main.cpp        # Full source code (OOP + file handling)
├── students.txt    # Auto-created on first save; stores all records
└── README.md       # This file
```

> **Note:** `students.txt` is created automatically when you add the first student. You do not need to create it manually.

---

## How to Compile

Make sure you have **g++** installed. Open a terminal in the `StudentManagementSystem` folder and run:

```bash
g++ main.cpp -o StudentManagementSystem
```

---

## How to Run

**On Windows:**
```bash
StudentManagementSystem.exe
```

**On Linux / macOS:**
```bash
./StudentManagementSystem
```

---

## How to Use

1. Run the program.
2. A menu will appear with options 1–5.
3. Enter the number corresponding to your desired action.
4. Follow the on-screen prompts to enter student details.
5. All records are saved automatically to `students.txt` after every change.
6. Select **5** to exit. Your data will persist for the next session.

---

## Input Validation

- Menu accepts only numbers 1–5.
- Student ID must be a positive integer and must be unique.
- Name and Course fields cannot be empty.
- Age must be a realistic value (1–120).
- Deletion requires confirmation before removing the record.

---

## Technical Details

- **Language:** C++ (Standard C++98 compatible)
- **Compiler:** g++
- **Paradigm:** Object-Oriented Programming (OOP)
- **Storage:** Plain text file (`students.txt`) using `fstream`
- **Data format in file:** `ID|Name|Age|Course` (pipe-delimited, one record per line)
- **No external libraries used**

---

## Example Session

```
  ==========================================
       STUDENT MANAGEMENT SYSTEM
  ==========================================
  1. Add Student
  2. Update Student
  3. Delete Student
  4. Display All Students
  5. Exit
  ==========================================
  Enter your choice (1-5): 1

  ---- Add New Student ----
  Enter Student ID   : 101
  Enter Student Name : Alice Johnson
  Enter Age          : 20
  Enter Course       : Computer Science

  [Success] Student added successfully!
```
