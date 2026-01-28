# University Management System

A comprehensive console-based University Management System built with C++ that demonstrates Object-Oriented Programming (OOP) principles. The system manages students, professors, and courses with file persistence and role-based authentication.

## Features

### Admin Section
- **Student Management**
  - Add new students with ID, name, age, and password
  - View all students
  - Search students by ID
  - Update student details
  - Remove students
  - Enroll students in courses

- **Professor Management**
  - Add new professors with ID, name, age, and department
  - View all professors
  - Search professors by ID
  - Update professor details
  - Remove professors

- **Course Management**
  - Add new courses with ID and name
  - View all courses
  - Remove courses

### Student Section
- View personal details
- Enroll in courses
- View enrolled courses

## OOP Concepts Implemented

- **Inheritance**: `Student` and `Professor` classes inherit from the abstract `Person` base class
- **Polymorphism**: Virtual functions for `display()`, `saveToFile()`, and `loadFromFile()`
- **Encapsulation**: Private data members with public methods
- **Abstraction**: Pure virtual functions in the `Person` base class
- **File Handling**: Persistent data storage using text files

## Technical Requirements

- **Language**: C++
- **Compiler**: Any standard C++ compiler (g++, Dev-C++,MSVC, clang++)
- **Standard**: C++11 or later

## Installation & Usage

### Compilation

#### Using Dev-C++:
1. Open Dev-C++ IDE
2. Click `File` → `Open` and select `UniversityManagementSystem.cpp`
3. Press `F11` or click `Execute` → `Compile & Run`
4. The executable will be created automatically and run

#### Using g++ (Command Line):
```bash
g++ UniversityManagementSystem.cpp -o UniversityManagementSystem
```

#### Using MSVC (Command Line):
```bash
cl UniversityManagementSystem.cpp
```

### Running the Program

Windows:
```bash
UniversityManagementSystem.exe
```

Linux/Mac:
```bash
./UniversityManagementSystem
```

## Default Credentials

### Admin Access
- Username: `admin`
- Password: `admin123`

### Student Access
Students must be registered by an admin first, then can login with:
- Student ID (assigned during registration)
- Password (set during registration)

## Data Persistence

The system automatically saves data to the following files:
- `students.txt` - Student records
- `professors.txt` - Professor records
- `courses.txt` - Course records

These files are created automatically and loaded on program startup.

## System Architecture

```
Person (Abstract Base Class)
├── Student
└── Professor

Course (Independent Class)

University (Main Management Class)
├── Manages Students[]
├── Manages Professors[]
└── Manages Courses[]
```

## Menu Navigation

### Main Menu
1. Admin Section
2. Student Section
0. Exit

### Admin Menu Options
1. Add Student
2. Add Professor
3. Add Course
4. Enroll Student in Course
5. Display Students
6. Display Professors
7. Display Courses
8. Search Student by ID
9. Search Professor by ID
10. Remove Student
11. Remove Professor
12. Remove Course
13. Update Student Details
14. Update Professor Details
0. Exit Admin Section

### Student Menu Options
1. View My Details
2. Enroll in Course
0. Logout

## Limitations

- Maximum 100 entities (students, professors, courses) per category
- Maximum 100 courses per student enrollment
- Console-based interface only
- Text file storage (no database integration)

## Future Enhancements

- Database integration (MySQL/PostgreSQL)
- GUI implementation
- Grade management system
- Professor-specific functionalities
- Attendance tracking
- Fee management
- Report generation
- Email notifications
- Enhanced security with password encryption

## Project Structure

```
oop/
├── UniversityManagementSystem.cpp
├── README.md
├── students.txt (auto-generated)
├── professors.txt (auto-generated)
└── courses.txt (auto-generated)
```


## License

This project is created for educational and academic purposes as part of a university Object-Oriented Programming (OOP) course.


## Author

**Maha Sajid Khan**  
BS Computer Science Student
