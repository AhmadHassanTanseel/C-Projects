#include <iostream>
#include <windows.h>
#include <fstream>

using namespace std;

// Function prototypes
void displayHeader();
void displayMenu();
void adminMenu();
void studentMenu();
void addStudent(int index);
void deleteStudent();
void calculateAggregate(int studentIndex);
void displayStudentInfo(int rollNumber);
void saveStudentInfoToFile(int index);
void updateStudentFile();
void displayOfferedSubjects();
void aggregateCalculator();
void editStudentProfile();
int menu();
int loginMenu(); // Function to display initial menu for Admin/Student choice

// Global student arrays
int studentRoll[49];
char studentName[50][50]; // Using a 2D array to store names
int matricMarks[49];
int interMarks[49];
int ecatMarks[49];
char programPreference[50][50]; // Using a 2D array to store program preferences
float studentAggregate[49];

int main() {
    displayHeader();
    Sleep(2000);
    
    // Initial login menu for Admin/Student selection
    int userChoice = loginMenu();

    if (userChoice == 1) {
        // Admin Menu
        adminMenu();
    } else if (userChoice == 2) {
        // Student Menu
        studentMenu();
    } else {
        cout << "Invalid option! Exiting program..." << endl;
    }

    return 0;
}

// Function to display the header
void displayHeader() {
    cout << " /$$   /$$  /$$$$$$  /$$      /$$  /$$$$$$ " << endl;
    cout << "| $$  | $$ /$$__  $$| $$$    /$$$ /$$__  $$" << endl;
    cout << "| $$  | $$| $$  \\ $$| $$$$  /$$$$| $$  \\__/" << endl;
    cout << "| $$  | $$| $$$$$$$$| $$ $$/$$ $$|  $$$$$$ " << endl;
    cout << "| $$  | $$| $$__  $$| $$  $$$| $$ \\____  $$" << endl;
    cout << "| $$  | $$| $$  | $$| $$\\  $ | $$ /$$  \\ $$" << endl;
    cout << "|  $$$$$$/| $$  | $$| $$ \\/  | $$|  $$$$$$/" << endl;
    cout << " \\______/ |__/  |__/|__/     |__/ \\______/" << endl;
}

// Function to display the login menu (Admin or Student)
int loginMenu() {
    int choice;
    cout << "\nWelcome to University Admission Management System\n";
    cout << "=============================================\n";
    cout << "1. Admin Menu\n";
    cout << "2. Student Menu\n";
    cout << "0. Exit\n";
    cout << "Enter your choice: ";
    cin >> choice;
    return choice;
}

// Function to display the menu for Admin
void adminMenu() {
    int option;
    while (true) {
    
        displayMenu();
        option = menu();
        if (option == 1) {
            int rollNumber;
            cout << "Enter student roll/registration number: ";
            cin >> rollNumber;
            cin.ignore();
            addStudent(rollNumber);
        } else if (option == 2) {
            int rollNumber;
            cout << "Enter student roll number to view info: ";
            cin >> rollNumber;
            displayStudentInfo(rollNumber);
        } else if (option == 3) {
            deleteStudent();
        } else if (option == 4) {
            displayOfferedSubjects();
        } else if (option == 5) {
            aggregateCalculator();
        } else if (option == 6) {
            editStudentProfile();
        } else if (option == 0) {
            cout << "Exiting Admin Menu.\n";
            break;
        } else {
            cout << "Invalid option selected!" << endl;
        }
    }
}

// Function to display the menu for Student
void studentMenu() {
    int option;
    while (true) {
        cout << "\nStudent Menu:\n";
        cout << "1 - Add Student\n";
        cout << "2 - Update Profile\n";
        cout << "0 - Exit\n";
        cout << "Enter your choice: ";
        cin >> option;

        if (option == 1) {
            int rollNumber;
            cout << "Enter student roll/registration number: ";
            cin >> rollNumber;
            addStudent(rollNumber);
        } else if (option == 2) {
            editStudentProfile();
        } else if (option == 0) {
            cout << "Exiting Student Menu.\n";
            break;
        } else {
            cout << "Invalid option selected!" << endl;
        }
    }
}

// Function to display the menu options
void displayMenu() {
    cout << "=========================================\n";
    cout << " University Admission Management System\n";
    cout << "=========================================\n\n";
    cout << "MENU" << endl;
    cout << "1 - Add Student" << endl;
    cout << "2 - View Students" << endl;
    cout << "3 - Delete Record" << endl;
    cout << "4 - View Offered Subjects" << endl;
    cout << "5 - Aggregate Calculator" << endl;
    cout << "6 - Edit Student Profile" << endl;
    cout << "0 - Exit" << endl;
}

// Function to display the menu options
int menu() {
    int option;
    cout << "---MENU---" << endl;
    cout << "Enter option: ";
    cin >> option;
    return option;
}

// Function to add student details
void addStudent(int index) {
    studentRoll[index - 1] = index;
    index = index - 1;

    cout << "Enter Name: ";
    cin.ignore();
    cin.getline(studentName[index], 50); // Using getline to read the name

    cout << "Enter Matric Marks: ";
    cin >> matricMarks[index];

    cout << "Enter Inter Marks: ";
    cin >> interMarks[index];

    cout << "Enter ECAT Marks: ";
    cin >> ecatMarks[index];

    cout << "Enter Program Preference: ";
    cin.ignore();
    cin.getline(programPreference[index], 50); // Using getline to read program preference

    calculateAggregate(index);
    saveStudentInfoToFile(index);
    system("cls");
    cout << "Student Added Successfully" << endl;
}

// Function to display a student's details
void displayStudentInfo(int rollNumber) {
    ifstream inFile("students.txt");
    char line[256];
    bool found = false;

    if (inFile.is_open()) {
        while (inFile.getline(line, 256)) {
            int fileRollNumber = 0;
            int i = 0;
            while (line[i] != ',' && line[i] != '\0') {
                fileRollNumber = fileRollNumber * 10 + (line[i] - '0');
                i++;
            }

            if (fileRollNumber == rollNumber) {
                system("cls");
                cout << "Student Details:\n";
                int fieldIndex = 0;
                char field[50];
                int fieldPos = 0;
                i++; // Skip the comma
                while (line[i] != '\0') {
                    if (line[i] == ',') {
                        field[fieldPos] = '\0';
                        if (fieldIndex == 0) {
                            cout << "Roll Number: " << field << "\n";
                        } else if (fieldIndex == 1) {
                            cout << "Name: " << field << "\n";
                        } else if (fieldIndex == 2) {
                            cout << "Matric Marks: " << field << "\n";
                        } else if (fieldIndex == 3) {
                            cout << "Inter Marks: " << field << "\n";
                        } else if (fieldIndex == 4) {
                            cout << "ECAT Marks: " << field << "\n";
                        } else if (fieldIndex == 5) {
                            cout << "Aggregate: " << field << "\n";
                        } else if (fieldIndex == 6) {
                            cout << "Program Preference: " << field << "\n";
                        }
                        fieldIndex++;
                        fieldPos = 0;
                    } else {
                        field[fieldPos++] = line[i];
                    }
                    i++;
                }
                found = true;
                break;
            }
        }
        inFile.close();
    } else {
        system("cls");
        cout << "Unable to open file.\n";
    }

    if (!found) {
        system("cls");
        cout << "No student found with Roll Number " << rollNumber << "\n";
    }
}

// Function to calculate student aggregate
void calculateAggregate(int studentIndex) {
    studentAggregate[studentIndex] =
        ((matricMarks[studentIndex] * 0.17) / 1100) * 100 +
        ((interMarks[studentIndex] * 0.33) / 1200) * 100 +
        ((ecatMarks[studentIndex] * 0.50) / 400) * 100;
}

// Function to delete student record
void deleteStudent() {
    int rollNumber, confirmation;
    cout << "Enter roll number of student to delete: ";
    cin >> rollNumber;

    cout << "Are you sure you want to delete the student (1 for Yes, 0 for No)? ";
    cin >> confirmation;

    if (confirmation == 1) {
        system("cls");
        cout << "Deleting student with Roll Number " << rollNumber << "\n";
    } else {
        system("cls");
        cout << "Student deletion cancelled.\n";
    }
}

// Function to update the student file
void updateStudentFile() {
    // Implementation remains the same as in your provided code.
}

// Function to save student info to file
void saveStudentInfoToFile(int index) {
    ofstream outFile("students.txt", ios::app);
    outFile << studentRoll[index] << "," 
            << studentName[index] << ","
            << matricMarks[index] << ","
            << interMarks[index] << ","
            << ecatMarks[index] << ","
            << studentAggregate[index] << ","
            << programPreference[index] << "\n";
    outFile.close();
}

// Function to display offered subjects
void displayOfferedSubjects() {
    system("cls");
    cout << "Offered Computer Science Fields:\n";
    cout << "1. Computer Science\n";
    cout << "2. Software Engineering\n";
    cout << "3. Artificial Intelligence\n";
    cout << "4. Data Science\n";
    cout << "5. Information Technology\n";
    cout << "6. Cyber Security\n";
    cout << "7. Cloud Computing\n";
    cout << "8. Web Development\n";
    cout << "9. Mobile App Development\n";
    cout << "10. Game Development\n";
    cout << "Press any key to return to the main menu.\n";
    cin.ignore();
    cin.get();
    system("cls");
}

// Function to calculate aggregate for any student
void aggregateCalculator() {
    // Implementation remains the same as in your provided code.
}

// Function to edit student profile
void editStudentProfile() {
    system("cls");
    cout << "Enter your new details:\n";
    cout << "Name: ";
    cin.ignore();
    cin.getline(studentName[0], 50);
    cout << "Matric Marks: ";
    cin >> matricMarks[0];
    cout << "Inter Marks: ";
    cin >> interMarks[0];
    cout << "ECAT Marks: ";
    cin >> ecatMarks[0];
    cout << "Program Preference: ";
    cin.ignore();
    cin.getline(programPreference[0], 50);
    calculateAggregate(0);
    saveStudentInfoToFile(0);
    system("cls");
    cout << "Profile Updated Successfully!\n";
}

