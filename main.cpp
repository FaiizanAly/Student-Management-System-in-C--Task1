// ============================================================
//  Student Management System
//  File    : main.cpp
//  Purpose : Console-based CRUD system for student records
//            using OOP and file handling (fstream).
//  Compile : g++ main.cpp -o StudentManagementSystem
//  Run     : ./StudentManagementSystem  (Linux/Mac)
//            StudentManagementSystem.exe  (Windows)
// ============================================================

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>   // for atoi()
using namespace std;

// ============================================================
//  Constants
// ============================================================
const string FILE_NAME   = "students.txt"; // persistent storage file
const int    MAX_RECORDS = 100;            // maximum number of students
const char   DELIMITER   = '|';           // field separator in file

// ============================================================
//  Class: Student
//  Represents a single student with four attributes.
// ============================================================
class Student
{
private:
    int    id;      // unique student identifier
    string name;    // full name
    int    age;     // age in years
    string course;  // enrolled course

public:
    // ---- Constructors ----------------------------------------
    Student() : id(0), name(""), age(0), course("") {}

    Student(int id, const string& name, int age, const string& course)
        : id(id), name(name), age(age), course(course) {}

    // ---- Getters ---------------------------------------------
    int    getId()     const { return id;     }
    string getName()   const { return name;   }
    int    getAge()    const { return age;    }
    string getCourse() const { return course; }

    // ---- Setters ---------------------------------------------
    void setName  (const string& n) { name   = n; }
    void setAge   (int a)           { age    = a; }
    void setCourse(const string& c) { course = c; }

    // ---- Display one student record on screen ----------------
    void display() const
    {
        cout << "  ID     : " << id     << "\n"
             << "  Name   : " << name   << "\n"
             << "  Age    : " << age    << "\n"
             << "  Course : " << course << "\n";
    }
};

// ============================================================
//  Global in-memory storage  (no STL containers used)
// ============================================================
Student students[MAX_RECORDS]; // array of all loaded students
int     studentCount = 0;      // number of students currently loaded

// ============================================================
//  Function Prototypes
// ============================================================
void loadFromFile();
void saveToFile();
int  findIndexById(int id);
void addStudent();
void updateStudent();
void deleteStudent();
void displayAllStudents();
void showMenu();

// ============================================================
//  loadFromFile()
//  Reads all student records from students.txt into the array.
//  If the file does not exist, it is created on the first save.
// ============================================================
void loadFromFile()
{
    ifstream file(FILE_NAME.c_str());

    // If file does not exist yet, nothing to load
    if (!file.is_open())
        return;

    studentCount = 0;
    string line;

    while (getline(file, line) && studentCount < MAX_RECORDS)
    {
        // Skip blank lines
        if (line.empty())
            continue;

        // Expected format:  id|name|age|course
        size_t pos1 = line.find(DELIMITER);
        size_t pos2 = line.find(DELIMITER, pos1 + 1);
        size_t pos3 = line.find(DELIMITER, pos2 + 1);

        // Skip malformed lines
        if (pos1 == string::npos || pos2 == string::npos || pos3 == string::npos)
            continue;

        int    id     = atoi(line.substr(0, pos1).c_str());
        string name   = line.substr(pos1 + 1, pos2 - pos1 - 1);
        int    age    = atoi(line.substr(pos2 + 1, pos3 - pos2 - 1).c_str());
        string course = line.substr(pos3 + 1);

        students[studentCount++] = Student(id, name, age, course);
    }

    file.close();
}

// ============================================================
//  saveToFile()
//  Overwrites students.txt with the current in-memory records.
//  Creates the file automatically if it does not exist.
// ============================================================
void saveToFile()
{
    ofstream file(FILE_NAME.c_str());

    if (!file.is_open())
    {
        cout << "\n  [Error] Could not open file for writing.\n";
        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        file << students[i].getId()     << DELIMITER
             << students[i].getName()   << DELIMITER
             << students[i].getAge()    << DELIMITER
             << students[i].getCourse() << "\n";
    }

    file.close();
}

// ============================================================
//  findIndexById()
//  Searches the array for a student with the given ID.
//  Returns the array index if found, or -1 if not found.
// ============================================================
int findIndexById(int id)
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].getId() == id)
            return i;
    }
    return -1; // not found
}

// ============================================================
//  addStudent()
//  Prompts the user for student details and appends the new
//  student to the array and to the file.
// ============================================================
void addStudent()
{
    cout << "\n  ---- Add New Student ----\n";

    // Check capacity
    if (studentCount >= MAX_RECORDS)
    {
        cout << "  [Error] Maximum record limit (" << MAX_RECORDS << ") reached.\n";
        return;
    }

    int id;
    cout << "  Enter Student ID   : ";
    cin  >> id;

    // Validate: ID must be positive
    if (id <= 0)
    {
        cout << "  [Error] ID must be a positive number.\n";
        return;
    }

    // Validate: ID must be unique
    if (findIndexById(id) != -1)
    {
        cout << "  [Error] A student with ID " << id << " already exists.\n";
        return;
    }

    cin.ignore(); // flush newline left by cin >>

    string name;
    cout << "  Enter Student Name : ";
    getline(cin, name);

    // Validate: name must not be empty
    if (name.empty())
    {
        cout << "  [Error] Name cannot be empty.\n";
        return;
    }

    int age;
    cout << "  Enter Age          : ";
    cin  >> age;

    // Validate: age must be realistic
    if (age <= 0 || age > 120)
    {
        cout << "  [Error] Please enter a valid age.\n";
        return;
    }

    cin.ignore();

    string course;
    cout << "  Enter Course       : ";
    getline(cin, course);

    // Validate: course must not be empty
    if (course.empty())
    {
        cout << "  [Error] Course cannot be empty.\n";
        return;
    }

    // Add to array and persist
    students[studentCount++] = Student(id, name, age, course);
    saveToFile();

    cout << "\n  [Success] Student added successfully!\n";
}

// ============================================================
//  updateStudent()
//  Finds a student by ID and lets the user update their
//  name, age, and course. ID cannot be changed.
// ============================================================
void updateStudent()
{
    cout << "\n  ---- Update Student ----\n";

    int id;
    cout << "  Enter Student ID to update : ";
    cin  >> id;

    int index = findIndexById(id);
    if (index == -1)
    {
        cout << "  [Error] No student found with ID " << id << ".\n";
        return;
    }

    // Show current record before updating
    cout << "\n  Current Record:\n";
    cout << "  ---------------------------\n";
    students[index].display();
    cout << "  ---------------------------\n";
    cout << "  Enter new details below:\n";

    cin.ignore();

    string name;
    cout << "  New Name   : ";
    getline(cin, name);

    if (name.empty())
    {
        cout << "  [Error] Name cannot be empty.\n";
        return;
    }

    int age;
    cout << "  New Age    : ";
    cin  >> age;

    if (age <= 0 || age > 120)
    {
        cout << "  [Error] Please enter a valid age.\n";
        return;
    }

    cin.ignore();

    string course;
    cout << "  New Course : ";
    getline(cin, course);

    if (course.empty())
    {
        cout << "  [Error] Course cannot be empty.\n";
        return;
    }

    // Apply updates and persist
    students[index].setName(name);
    students[index].setAge(age);
    students[index].setCourse(course);
    saveToFile();

    cout << "\n  [Success] Student record updated successfully!\n";
}

// ============================================================
//  deleteStudent()
//  Removes a student record by ID by shifting the remaining
//  elements in the array and rewriting the file.
// ============================================================
void deleteStudent()
{
    cout << "\n  ---- Delete Student ----\n";

    int id;
    cout << "  Enter Student ID to delete : ";
    cin  >> id;

    int index = findIndexById(id);
    if (index == -1)
    {
        cout << "  [Error] No student found with ID " << id << ".\n";
        return;
    }

    // Show the record that will be deleted
    cout << "\n  Record to be deleted:\n";
    cout << "  ---------------------------\n";
    students[index].display();
    cout << "  ---------------------------\n";

    // Confirm before deleting
    char confirm;
    cout << "  Are you sure you want to delete this record? (y/n): ";
    cin  >> confirm;

    if (confirm != 'y' && confirm != 'Y')
    {
        cout << "  Deletion cancelled.\n";
        return;
    }

    // Shift all elements after the deleted index one position left
    for (int i = index; i < studentCount - 1; i++)
    {
        students[i] = students[i + 1];
    }
    studentCount--;

    saveToFile();
    cout << "\n  [Success] Student record deleted successfully!\n";
}

// ============================================================
//  displayAllStudents()
//  Prints all student records currently stored.
// ============================================================
void displayAllStudents()
{
    cout << "\n  ---- All Student Records ----\n";

    if (studentCount == 0)
    {
        cout << "  No records found.\n";
        return;
    }

    cout << "  ============================================\n";
    for (int i = 0; i < studentCount; i++)
    {
        cout << "  Record #" << (i + 1) << ":\n";
        students[i].display();
        cout << "  --------------------------------------------\n";
    }
    cout << "  Total Students: " << studentCount << "\n";
    cout << "  ============================================\n";
}

// ============================================================
//  showMenu()
//  Prints the main menu to the console.
// ============================================================
void showMenu()
{
    cout << "\n  ==========================================\n";
    cout << "       STUDENT MANAGEMENT SYSTEM\n";
    cout << "  ==========================================\n";
    cout << "  1. Add Student\n";
    cout << "  2. Update Student\n";
    cout << "  3. Delete Student\n";
    cout << "  4. Display All Students\n";
    cout << "  5. Exit\n";
    cout << "  ==========================================\n";
    cout << "  Enter your choice (1-5): ";
}

// ============================================================
//  main()
//  Entry point: loads records, shows menu, and handles user
//  input in a loop until the user chooses to exit.
// ============================================================
int main()
{
    // Load any previously saved records from file
    loadFromFile();

    int choice;

    do
    {
        showMenu();

        // Validate: ensure the user enters a number
        if (!(cin >> choice))
        {
            cin.clear();                    // clear error flag
            cin.ignore(1000, '\n');         // discard invalid input
            cout << "\n  [Error] Invalid input. Please enter a number between 1 and 5.\n";
            continue;
        }

        switch (choice)
        {
            case 1: addStudent();        break;
            case 2: updateStudent();     break;
            case 3: deleteStudent();     break;
            case 4: displayAllStudents(); break;
            case 5: cout << "\n  Goodbye! All records have been saved.\n\n"; break;
            default:
                cout << "\n  [Error] Invalid choice. Please enter a number between 1 and 5.\n";
        }

    } while (choice != 5);

    return 0;
}
