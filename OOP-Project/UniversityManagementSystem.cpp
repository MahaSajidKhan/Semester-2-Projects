#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_ENTITIES = 100;  // Maximum number of students, professors, and courses

// Base class: Person
class Person {
protected:
    string name;
    int age;
public:
    Person() : name(""), age(0) {}
    Person(string n, int a) : name(n), age(a) {}
    virtual void display() const = 0; // Pure virtual function
    virtual void saveToFile(ofstream& file) const = 0; // Pure virtual function
    virtual void loadFromFile(ifstream& file) = 0; // Pure virtual function
};

// Derived class: Student
class Student : public Person {
private:
    int studentID;
    string password;
    string enrolledCourses[MAX_ENTITIES];
    int courseCount;
public:
    Student() : Person(), studentID(0), courseCount(0) {}

    int getID() const { return studentID; }
    string getPassword() const { return password; }

    void enrollCourse(const string& course) {
        if (courseCount < MAX_ENTITIES) {
            enrolledCourses[courseCount++] = course;
        } else {
            cout << "Maximum courses reached for this student." << endl;
        }
    }

    void display() const override {
        cout << "Student ID: " << studentID << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Enrolled Courses: ";
        for (int i = 0; i < courseCount; ++i) {
            cout << enrolledCourses[i] << " ";
        }
        cout << endl;
    }

    void saveToFile(ofstream& file) const override {
        file << studentID << endl;
        file << name << endl;
        file << age << endl;
        file << password << endl;
        file << courseCount << endl;
        for (int i = 0; i < courseCount; ++i) {
            file << enrolledCourses[i] << endl;
        }
    }

    void loadFromFile(ifstream& file) override {
        file >> studentID;
        file.ignore();
        getline(file, name);
        file >> age;
        file.ignore();
        getline(file, password);
        file >> courseCount;
        file.ignore();
        for (int i = 0; i < courseCount; ++i) {
            getline(file, enrolledCourses[i]);
        }
    }

    void inputDetails() {
        cout << "Enter Student ID: ";
        cin >> studentID;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Password: ";
        cin.ignore();
        getline(cin, password);
    }
};

// Derived class: Professor
class Professor : public Person {
private:
    int professorID;
    string department;
public:
    Professor() : Person(), professorID(0), department("") {}

    int getID() const { return professorID; }

    void display() const override {
        cout << "Professor ID: " << professorID << endl;
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Department: " << department << endl;
    }

    void saveToFile(ofstream& file) const override {
        file << professorID << endl;
        file << name << endl;
        file << age << endl;
        file << department << endl;
    }

    void loadFromFile(ifstream& file) override {
        file >> professorID;
        file.ignore();
        getline(file, name);
        file >> age;
        file.ignore();
        getline(file, department);
    }

    void inputDetails() {
        cout << "Enter Professor ID: ";
        cin >> professorID;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cout << "Enter Department: ";
        cin.ignore();
        getline(cin, department);
    }
};

// Class: Course
class Course {
private:
    string courseName;
    int courseID;
public:
    Course() : courseName(""), courseID(0) {}

    int getID() const { return courseID; }
    string getName() const { return courseName; }

    void display() const {
        cout << "Course ID: " << courseID << endl;
        cout << "Course Name: " << courseName << endl;
    }

    void saveToFile(ofstream& file) const {
        file << courseID << endl;
        file << courseName << endl;
    }

    void loadFromFile(ifstream& file) {
        file >> courseID;
        file.ignore();
        getline(file, courseName);
    }

    void inputDetails() {
        cout << "Enter Course ID: ";
        cin >> courseID;
        cout << "Enter Course Name: ";
        cin.ignore();
        getline(cin, courseName);
    }
};

// Class: University
class University {
private:
    Student students[MAX_ENTITIES];
    Professor professors[MAX_ENTITIES];
    Course courses[MAX_ENTITIES];
    int studentCount;
    int professorCount;
    int courseCount;

    void saveStudentsToFile() {
        ofstream file("students.txt");
        file << studentCount << endl;
        for (int i = 0; i < studentCount; ++i) {
            students[i].saveToFile(file);
        }
        file.close();
    }

    void saveProfessorsToFile() {
        ofstream file("professors.txt");
        file << professorCount << endl;
        for (int i = 0; i < professorCount; ++i) {
            professors[i].saveToFile(file);
        }
        file.close();
    }

    void saveCoursesToFile() {
        ofstream file("courses.txt");
        file << courseCount << endl;
        for (int i = 0; i < courseCount; ++i) {
            courses[i].saveToFile(file);
        }
        file.close();
    }

public:
    University() : studentCount(0), professorCount(0), courseCount(0) {}

    void addStudent() {
        if (studentCount < MAX_ENTITIES) {
            students[studentCount].inputDetails();
            ++studentCount;
            saveStudentsToFile();
        } else {
            cout << "Maximum students reached." << endl;
        }
    }

    void addProfessor() {
        if (professorCount < MAX_ENTITIES) {
            professors[professorCount].inputDetails();
            ++professorCount;
            saveProfessorsToFile();
        } else {
            cout << "Maximum professors reached." << endl;
        }
    }

    void addCourse() {
        if (courseCount < MAX_ENTITIES) {
            courses[courseCount].inputDetails();
            ++courseCount;
            saveCoursesToFile();
        } else {
            cout << "Maximum courses reached." << endl;
        }
    }

    void enrollStudentInCourse() {
        int studentID, courseID;
        cout << "Enter Student ID: ";
        cin >> studentID;
        cout << "Enter Course ID: ";
        cin >> courseID;

        int studentIndex = -1, courseIndex = -1;
        for (int i = 0; i < studentCount; ++i) {
            if (students[i].getID() == studentID) {
                studentIndex = i;
                break;
            }
        }

        for (int i = 0; i < courseCount; ++i) {
            if (courses[i].getID() == courseID) {
                courseIndex = i;
                break;
            }
        }

        if (studentIndex != -1 && courseIndex != -1) {
            students[studentIndex].enrollCourse(courses[courseIndex].getName());
            saveStudentsToFile();
        } else {
            cout << "Student or Course not found." << endl;
        }
    }

    void displayStudents() const {
        for (int i = 0; i < studentCount; ++i) {
            students[i].display();
            cout << "-------------------" << endl;
        }
    }

    void displayProfessors() const {
        for (int i = 0; i < professorCount; ++i) {
            professors[i].display();
            cout << "-------------------" << endl;
        }
    }

    void displayCourses() const {
        for (int i = 0; i < courseCount; ++i) {
            courses[i].display();
            cout << "-------------------" << endl;
        }
    }

    void searchStudentByID() const {
        int id;
        cout << "Enter Student ID: ";
        cin >> id;

        for (int i = 0; i < studentCount; ++i) {
            if (students[i].getID() == id) {
                students[i].display();
                return;
            }
        }
        cout << "Student not found." << endl;
    }

    void searchProfessorByID() const {
        int id;
        cout << "Enter Professor ID: ";
        cin >> id;

        for (int i = 0; i < professorCount; ++i) {
            if (professors[i].getID() == id) {
                professors[i].display();
                return;
            }
        }
        cout << "Professor not found." << endl;
    }

   void removeStudent() {
        int id;
        cout << "Enter Student ID: ";
        cin >> id;

        for (int i = 0; i < studentCount; ++i) {
            if (students[i].getID() == id) {
                for (int j = i; j < studentCount - 1; ++j) {
                    students[j] = students[j + 1];
                }
                --studentCount;
                saveStudentsToFile();
                cout << "Student removed." << endl;
                return;
            }
        }
        cout << "Student not found." << endl;
    }

    void removeProfessor() {
        int id;
        cout << "Enter Professor ID: ";
        cin >> id;

        for (int i = 0; i < professorCount; ++i) {
            if (professors[i].getID() == id) {
                for (int j = i; j < professorCount - 1; ++j) {
                    professors[j] = professors[j + 1];
                }
                --professorCount;
                saveProfessorsToFile();
                cout << "Professor removed." << endl;
                return;
            }
        }
        cout << "Professor not found." << endl;
    }

    void removeCourse() {
        int id;
        cout << "Enter Course ID: ";
        cin >> id;

        for (int i = 0; i < courseCount; ++i) {
            if (courses[i].getID() == id) {
                for (int j = i; j < courseCount - 1; ++j) {
                    courses[j] = courses[j + 1];
                }
                --courseCount;
                saveCoursesToFile();
                cout << "Course removed." << endl;
                return;
            }
        }
        cout << "Course not found." << endl;
    }

    void updateStudentDetails() {
        int id;
        cout << "Enter Student ID to update: ";
        cin >> id;

        for (int i = 0; i < studentCount; ++i) {
            if (students[i].getID() == id) {
                cout << "Updating details for Student ID: " << id << endl;
                students[i].inputDetails();
                saveStudentsToFile();
                return;
            }
        }
        cout << "Student not found." << endl;
    }

    void updateProfessorDetails() {
        int id;
        cout << "Enter Professor ID to update: ";
        cin >> id;

        for (int i = 0; i < professorCount; ++i) {
            if (professors[i].getID() == id) {
                cout << "Updating details for Professor ID: " << id << endl;
                professors[i].inputDetails();
                saveProfessorsToFile();
                return;
            }
        }
        cout << "Professor not found." << endl;
    }

    void loadFromFiles() {
        ifstream studentFile("students.txt");
        if (studentFile.is_open()) {
            studentFile >> studentCount;
            studentFile.ignore();
            for (int i = 0; i < studentCount; ++i) {
                students[i].loadFromFile(studentFile);
            }
            studentFile.close();
        }

        ifstream professorFile("professors.txt");
        if (professorFile.is_open()) {
            professorFile >> professorCount;
            professorFile.ignore();
            for (int i = 0; i < professorCount; ++i) {
                professors[i].loadFromFile(professorFile);
            }
            professorFile.close();
        }

        ifstream courseFile("courses.txt");
        if (courseFile.is_open()) {
            courseFile >> courseCount;
            courseFile.ignore();
            for (int i = 0; i < courseCount; ++i) {
                courses[i].loadFromFile(courseFile);
            }
            courseFile.close();
        }
    }

    bool authenticateAdmin() {
        string username, password;
        cout << "Enter admin username: ";
        cin >> username;
        cout << "Enter admin password: ";
        cin >> password;

        return username == "admin" && password == "admin123";
    }

    bool authenticateStudent(int& studentIndex) {
        int studentID;
        string password;
        cout << "Enter Student ID: ";
        cin >> studentID;
        cout << "Enter Password: ";
        cin >> password;

        for (int i = 0; i < studentCount; ++i) {
            if (students[i].getID() == studentID && students[i].getPassword() == password) {
                studentIndex = i;
                return true;
            }
        }
        return false;
    }

    void adminSection() {
        if (!authenticateAdmin()) {
            cout << "Authentication failed. Exiting admin section." << endl;
            return;
        }

        int choice;
        do {
            cout << "Admin Section" << endl;
            cout << "1. Add Student" << endl;
            cout << "2. Add Professor" << endl;
            cout << "3. Add Course" << endl;
            cout << "4. Enroll Student in Course" << endl;
            cout << "5. Display Students" << endl;
            cout << "6. Display Professors" << endl;
            cout << "7. Display Courses" << endl;
            cout << "8. Search Student by ID" << endl;
            cout << "9. Search Professor by ID" << endl;
            cout << "10. Remove Student" << endl;
            cout << "11. Remove Professor" << endl;
            cout << "12. Remove Course" << endl;
            cout << "13. Update Student Details" << endl;
            cout << "14. Update Professor Details" << endl;
            cout << "0. Exit Admin Section" << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addStudent();
                    break;
                case 2:
                    addProfessor();
                    break;
                case 3:
                    addCourse();
                    break;
                case 4:
                    enrollStudentInCourse();
                    break;
                case 5:
                    displayStudents();
                    break;
                case 6:
                    displayProfessors();
                    break;
                case 7:
                    displayCourses();
                    break;
                case 8:
                    searchStudentByID();
                    break;
                case 9:
                    searchProfessorByID();
                    break;
                case 10:
                    removeStudent();
                    break;
                case 11:
                    removeProfessor();
                    break;
                case 12:
                    removeCourse();
                    break;
                case 13:
                    updateStudentDetails();
                    break;
                case 14:
                    updateProfessorDetails();
                    break;
                case 0:
                    cout << "Exiting Admin Section..." << endl;
                    break;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        } while (choice != 0);
    }

    void studentSection() {
        int studentIndex;
        if (!authenticateStudent(studentIndex)) {
            cout << "Authentication failed. Exiting student section." << endl;
            return;
        }

        int choice;
        do {
            cout << "Student Section" << endl;
            cout << "1. View My Details" << endl;
            cout << "2. Enroll in Course" << endl;
            cout << "0. Logout" << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    students[studentIndex].display();
                    break;
                case 2: {
                    int courseID;
                    cout << "Enter Course ID to enroll: ";
                    cin >> courseID;
                    for (int i = 0; i < courseCount; ++i) {
                        if (courses[i].getID() == courseID) {
                            students[studentIndex].enrollCourse(courses[i].getName());
                            saveStudentsToFile();
                            cout << "Enrolled in course: " << courses[i].getName() << endl;
                            break;
                        }
                    }
                    break;
                }
                case 0:
                    cout << "Logging out..." << endl;
                    break;
                default:
                    cout << "Invalid choice! Please try again." << endl;
            }
        } while (choice != 0);
    }
};

int main() {
    University uni;
    uni.loadFromFiles();

    int choice;
    do {
        cout << "1. Admin Section" << endl;
        cout << "2. Student Section" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                uni.adminSection();
                break;
            case 2:
                uni.studentSection();
                break;
            case 0:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 0);

    return 0;
}
