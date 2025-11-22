#include <iostream>
#include <fstream>
//#include <string>
#include <windows.h>
using namespace std;

// Constants for file names
const string PROJECT_FILE = "projects.txt";
const string MESSAGE_FILE = "messages.txt";
const string SERVICE_REQUEST_FILE = "service_requests.txt";
const string TASK_FILE = "tasks.txt";
const string HOURS_FILE = "working_hours.txt";  // To store logged hours
const string NOTES_FILE = "internal_notes.txt";  // To store internal notes

// Arrays to store basic data
string projectTitles[5];
string projectStatuses[5];
string assignedWorkers[5];
string clientNames[5];

string inboxMessages[100];
string serviceRequests[100];
int messageCount = 0;
int serviceRequestCount = 0;

string workerTasks[5];
bool taskStatus[5];  // true for completed, false for pending
double workerHours[5];  // Array to store logged hours for each task
string workerNotes[5];  // Array to store internal notes for each task

// Function declarations
void loadData();
void saveData();
void loadInboxMessages();
void loadServiceRequests();
void loadTasks();
void loadWorkingHours();
void loadInternalNotes();

void logo();
void mainMenu();
void userMenu();
void workerMenu();
void adminMenu();
void exit();

// Client Features
void viewPortfolio();
void requestService();
void messagingSystem();

// Worker Features
void viewTasks();
void updateTaskStatus();
void logHours();
void addInternalNote();  // New function to add internal notes
void viewInternalNotes();  // Function to view internal notes

// Admin Features
void viewAllProjects();
void assignTasks();
void viewReports();
void viewInbox();
void viewServiceRequests();
void viewLoggedHours();  // New function to view logged hours

// Function to clear the console screen
void clearScreen() {
    system("cls"); 
}

// Function to wait for key press before returning to the parent menu
void waitForKeyPress() {
    cout << "\nPress any key to continue... ";
    cin.ignore();  // Ignore any leftover input in the buffer
    cin.get();     // Wait for the user to press a key
}

int main() {
    loadData();  // Load all data from files at the start
    mainMenu();  // Start by showing the main menu
    return 0;
}

// Main Menu
void mainMenu() {
    int userType;
    logo();
    Sleep(5000);

    while (true) {
        clearScreen();  // Clear the screen before displaying the menu
        cout << "Welcome to Innovizo Hub!" << endl;
        cout << "1. User (Client)" << endl;
        cout << "2. Worker" << endl;
        cout << "3. Admin" << endl;
        cout << "4. Exit" << endl;
        cout << "Please select your role: ";
        cin >> userType;

        if (userType == 1) {
            clearScreen();
            userMenu();
        } else if (userType == 2) {
            clearScreen();
            workerMenu();
        } else if (userType == 3) {
            clearScreen();
            adminMenu();
        } else if (userType == 4) {
            saveData();
            clearScreen();
            cout << "Exiting... Goodbye!" << endl;
            exit();
            break;  // Exit the program
        } else {
            cout << "Invalid option. Please select a valid role." << endl;
        }
    }
}

// User Menu
void userMenu() {
    int option;
    while (true) {
        cout << "\nUser  Menu" << endl;
        cout << "1. View Portfolio" << endl;
        cout << "2. Request Service" << endl;
        cout << "3. Messaging System" << endl;
        cout << "4. Return to Main Menu" << endl;
        cout << "Select an option: ";
        cin >> option;

        if (option == 1) {
            viewPortfolio();  // Call to viewPortfolio
        } else if (option == 2) {
            requestService();
        } else if (option == 3) {
            messagingSystem();
        } else if (option == 4) {
            clearScreen();
            saveData();
            return;  // Return to Main Menu
        } else {
            cout << "Invalid option." << endl;
        }
    }
}

// Load data from files
void loadData() {
    // Load Projects Data
    ifstream projectFile(PROJECT_FILE);
    if (projectFile.is_open()) {
        for (int i = 0; i < 5; i++) {
            getline(projectFile, projectTitles [i]);
            getline(projectFile, projectStatuses[i]);
            getline(projectFile, assignedWorkers[i]);
            getline(projectFile, clientNames[i]);
        }
        projectFile.close();
    }

    // Load other data files
    loadInboxMessages();
    loadServiceRequests();
    loadTasks();
    loadWorkingHours();
    loadInternalNotes();
}

// Save data to files
void saveData() {
    ofstream projectFile(PROJECT_FILE);
    if (projectFile.is_open()) {
        for (int i = 0; i < 5; i++) {
            projectFile << projectTitles[i] << endl;
            projectFile << projectStatuses[i] << endl;
            projectFile << assignedWorkers[i] << endl;
            projectFile << clientNames[i] << endl;
        }
        projectFile.close();
    }

    // Save other data files
    ofstream messageFile(MESSAGE_FILE);
    for (int i = 0; i < messageCount; i++) {
        messageFile << inboxMessages[i] << endl;
    }
    messageFile.close();

    ofstream serviceFile(SERVICE_REQUEST_FILE);
    for (int i = 0; i < serviceRequestCount; i++) {
        serviceFile << serviceRequests[i] << endl;
    }
    serviceFile.close();

    ofstream taskFile(TASK_FILE);
    for (int i = 0; i < 5; i++) {
        taskFile << workerTasks[i] << endl;
        taskFile << taskStatus[i] << endl;
    }
    taskFile.close();

    ofstream hoursFile(HOURS_FILE);
    for (int i = 0; i < 5; i++) {
        hoursFile << workerHours[i] << endl;
    }
    hoursFile.close();

    ofstream notesFile(NOTES_FILE);
    for (int i = 0; i < 5; i++) {
        notesFile << workerNotes[i] << endl;
    }
    notesFile.close();
}

// Load inbox messages
void loadInboxMessages() {
    ifstream messageFile(MESSAGE_FILE);
    if (messageFile.is_open()) {
        while (getline(messageFile, inboxMessages[messageCount]) && messageCount < 100) {
            messageCount++;
        }
        messageFile.close();
    }
}

// Load service requests
void loadServiceRequests() {
    ifstream serviceFile(SERVICE_REQUEST_FILE);
    if (serviceFile.is_open()) {
        while (getline(serviceFile, serviceRequests[serviceRequestCount]) && serviceRequestCount < 100) {
            serviceRequestCount++;
        }
        serviceFile.close();
    }
}

// Load tasks
void loadTasks() {
    ifstream taskFile(TASK_FILE);
    if (taskFile.is_open()) {
        for (int i = 0; i < 5; i++) {
            getline(taskFile, workerTasks[i]);
            taskFile >> taskStatus[i];
            taskFile.ignore();  // Ignore the newline character
        }
        taskFile.close();
    }
}

// Load working hours
void loadWorkingHours() {
    ifstream hoursFile(HOURS_FILE);
    if (hoursFile.is_open()) {
        for (int i = 0; i < 5; i++) {
            hoursFile >> workerHours[i];
        }
        hoursFile.close();
    }
}

// Load internal notes
void loadInternalNotes() {
    ifstream notesFile(NOTES_FILE);
    if (notesFile.is_open()) {
        for (int i = 0; i < 5; i++) {
            getline(notesFile, workerNotes[i]);
        }
        notesFile.close();
    }
}

// View Portfolio
void viewPortfolio() {
    clearScreen();
    cout << "\n[Portfolio] - Showing completed tasks...\n" << endl;
    for (int i = 0; i < 5; i++) {
        if (taskStatus[i]) {  // Check if the task is completed
            cout << "Task: " << workerTasks[i] << " - Status: Completed" << endl;
            cout << "Hours Logged: " << workerHours[i] << endl;
            cout << "----------------------------------------" << endl;
        }
    }
    waitForKeyPress();  // Wait for user input before returning
}

// Request Service
void requestService() {
    clearScreen();
    cout << "\n[Request Service] - Please enter your service request:" << endl;
    string request;
    cin.ignore();
    getline(cin, request);
    serviceRequests[serviceRequestCount++] = request;
    cout << "Service request submitted successfully!" << endl;
    waitForKeyPress();
}

// Messaging System
void messagingSystem() {
    clearScreen();
    string message;
    cout << "\nEnter your message for the studio: ";
    cin.ignore();
    getline(cin, message);
    inboxMessages[messageCount++] = message;
    saveData();
    cout << "Message sent: " << message << endl;
    waitForKeyPress();
}

// Worker Menu
void workerMenu() {
    int option;
    while (true) {
        cout << "\nWorker Menu" << endl;
        cout << "1. View Tasks" << endl;
        cout << "2. Update Task Status" << endl;
        cout << "3. Log Hours" << endl;
        cout << "4. Add Internal Note" << endl;  // New option to add internal notes
        cout << "5. View Internal Notes" << endl;
        cout << "6. Return to Main Menu" << endl;
        cout << "Select an option: ";
        cin >> option;

        if (option == 1) {
            viewTasks();
        } else if (option == 2) {
            updateTaskStatus();
        } else if (option == 3) {
            logHours();
        } else if (option == 4) {
            addInternalNote();  // Call to add internal note
        } else if (option == 5) {
            viewInternalNotes();
        } else if (option == 6) {
            clearScreen();
            saveData();
            return;  // Return to Main Menu
        } else {
            cout << "Invalid option." << endl;
        }
    }
}

// View Tasks
void viewTasks() {
    clearScreen();
    cout << "\n[View Tasks] - Your assigned tasks:\n" << endl;
    for (int i = 0; i < 5; i++) {
        if (!assignedWorkers[i].empty()) {  // Check if the worker has been assigned a task
            cout << "Task: " << workerTasks[i] << " - Assigned to: " << assignedWorkers[i] 
                 << " - Status: " << (taskStatus[i] ? "Completed" : "Pending") << endl;
            cout << "----------------------------------------" << endl;
        }
    }
    waitForKeyPress();  // Wait for user input before returning
}

// Update Task Status
void updateTaskStatus() {
    clearScreen();
    cout << "\n[Update Task Status] - Enter task number to update (1-5): ";
    int taskNumber;
    cin >> taskNumber;
    if (taskNumber >= 1 && taskNumber <= 5) {
        taskStatus[taskNumber - 1] = true;  // Mark task as completed
        cout << "Task " << taskNumber << " marked as completed!" << endl;
    } else {
        cout << "Invalid task number." << endl;
    }
    waitForKeyPress();
}

// Log Hours
void logHours() {
    clearScreen();
    cout << "\n[Log Hours] - Enter task number to log hours (1-5): ";
    int taskNumber;
    cin >> taskNumber;
    if (taskNumber >= 1 && taskNumber <= 5) {
        cout << "Enter hours logged for task " << taskNumber << ": ";
        cin >> workerHours[taskNumber - 1];
        cout << "Hours logged successfully!" << endl;
    } else {
        cout << "Invalid task number." << endl;
    }
    waitForKeyPress();
}

// Add Internal Note
void addInternalNote() {
    clearScreen();
    cout << "\n[Add Internal Note] - Enter task number to add a note (1-5): ";
    int taskNumber;
    cin >> taskNumber;
    if (taskNumber >= 1 && taskNumber <= 5) {
        cout << "Enter your internal note for task " << taskNumber << ": ";
        cin.ignore();
        getline(cin, workerNotes[taskNumber - 1]);
        cout << "Internal note added successfully!" << endl;
    } else {
        cout << "Invalid task number." << endl;
    }
    waitForKeyPress();
}

// View Internal Notes
void viewInternalNotes() {
    clearScreen();
    cout << "\n[Internal Notes] - Your internal notes:\n" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "Note for Task " << i + 1 << ": " << workerNotes[i] << endl;
    }
    waitForKeyPress();  // Wait for user input before returning
}

// Admin Menu
void adminMenu() {
    int option;
    while (true) {
        cout << "\nAdmin Menu" << endl;
        cout << "1. View All Projects" << endl;
        cout << "2. Assign Tasks" << endl;
        cout << "3. View Reports" << endl;
        cout << "4. View Inbox" << endl;
        cout << "5. View Service Requests" << endl;
        cout << "6. View Logged Hours" << endl;
        cout << "7. Return to Main Menu" << endl;
        cout << "Select an option: ";
        cin >> option;

        if (option == 1) {
            viewAllProjects();  // Call to viewAllProjects
        } else if (option == 2) {
            assignTasks();
        } else if (option == 3) {
            viewReports();
        } else if (option == 4) {
            viewInbox();
        } else if (option == 5) {
            viewServiceRequests();
        } else if (option == 6) {
            viewLoggedHours();  // Call to viewLoggedHours
        } else if (option == 7) {
            clearScreen();
            saveData();
            return;  // Return to Main Menu
        } else {
            cout << "Invalid option." << endl;
        }
    }
}

// View All Projects
void viewAllProjects() {
    clearScreen();
    cout << "\n[View All Projects] - Displaying all assigned and completed tasks:\n" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "Project: " << projectTitles[i] << endl;
        cout << "Assigned Worker: " << assignedWorkers[i] << endl;
        cout << "Status: " << (taskStatus[i] ? "Completed" : "Pending") << endl;
        cout << "----------------------------------------" << endl;
    }
    waitForKeyPress();  // Wait for user input before returning
}

// Assign Tasks
void assignTasks() {
    clearScreen();
    cout << "\n[Assign Tasks] - Enter project number to assign a task (1-5): ";
    int projectNumber;
    cin >> projectNumber;
    if (projectNumber >= 1 && projectNumber <= 5) {
        cout << "Enter worker name to assign to project " << projectNumber << ": ";
        cin.ignore();
        getline(cin, assignedWorkers[projectNumber - 1]);
        
        // Assign the task to the worker
        cout << "Enter task description for project " << projectNumber << ": ";
        getline(cin, workerTasks[projectNumber - 1]);
        
        cout << "Task assigned successfully!" << endl;
    } else {
        cout << "Invalid project number." << endl;
    }
    waitForKeyPress();
}

// View Reports
void viewReports() {
    clearScreen();
    cout << "\n[View Reports] - Generating reports...\n" << endl;
    // Implementation for generating reports can be added here
    cout << "Reports generated successfully!" << endl;
    waitForKeyPress();
}

// View Inbox
void viewInbox() {
    clearScreen();
    cout << "\n[View Inbox] - Displaying inbox messages:\n" << endl;
    for (int i = 0; i < messageCount; i++) {
        cout << "Message " << i + 1 << ": " << inboxMessages[i] << endl;
    }
    waitForKeyPress();  // Wait for user input before returning
}

// View Service Requests
void viewServiceRequests() {
    clearScreen();
    cout << "\n[View Service Requests] - Displaying service requests:\n" << endl;
    for (int i = 0; i < serviceRequestCount; i++) {
        cout << "Request " << i + 1 << ": " << serviceRequests[i] << endl;
    }
    waitForKeyPress();  // Wait for user input before returning
}

// View Logged Hours
void viewLoggedHours() {
    clearScreen();
    cout << "\n[Logged Hours] - Displaying logged hours for each task:" << endl;
    for (int i = 0; i < 5; i++) {
        cout << "Task " << i + 1 << ": " << workerTasks[i] << endl;
        cout << "Logged Hours: " << workerHours[i] << endl;
        cout << "----------------------------------------" << endl;
    }
    waitForKeyPress();  // Wait for user input before returning
}
// View inbox (Admin)
/*void viewInbox() {
    clearScreen();
    cout << "\n[View Inbox] - Displaying all messages:" << endl;
    for (int i = 0; i < messageCount; i++) {
        cout << i + 1 << ". " << inboxMessages[i] << endl;
    }
    waitForKeyPress();
}*/

// Logo Function
void logo() {
    cout << " __       __  ________  __         ______    ______   __       __  ________        ________  ______               " << endl;
    cout << "/  |  _  /  |/        |/  |       /      \\  /      \\ /  \\     /  |/        |      /        |/      \\              " << endl;
    cout << "$$ | / \\ $$ |$$$$$$$$/ $$ |      /$$$$$$  |/$$$$$$  |$$  \\   /$$ |$$$$$$$$/       $$$$$$$$//$$$$$$  |            " << endl;
    cout << "$$ |/$  \\$$ |$$ |__    $$ |      $$ |  $$/ $$ |  $$ |$$$  \\ /$$$ |$$ |__             $$ |  $$ |  $$ |            " << endl;
    cout << "$$ /$$$  $$ |$$    |   $$ |      $$ |      $$ |  $$ |$$$$  /$$$$ |$$    |            $$ |  $$ |  $$ |            " << endl;
    cout << "$$ $$/$$ $$ |$$$$$/    $$ |      $$ |   __ $$ |  $$ |$$ $$ $$/$$ |$$$$$/             $$ |  $$ |  $$ |            " << endl;
    cout << "$$$$/  $$$$ |$$ |_____ $$ |_____ $$ \\__/  |$$ \\__$$ |$$ |$$$/ $$ |$$ |_____          $$ |  $$ \\__$$ |            " << endl;
    cout << "$$$/    $$$ |$$       |$$       |$$    $$/ $$    $$/ $$ | $/  $$ |$$       |         $$ |  $$    $$/              " << endl;
    cout << "$$/      $$/ $$$$$$$$/ $$$$$$$$/  $$$$$$/   $$$$$$/  $$/      $$/ $$$$$$$$/          $$/    $$$$$$/               " << endl;
    
    cout << "                                                                                                                  " << endl;
    cout << "                                                                                                                  " << endl;
    cout << " ______  __    __  __    __   ______   __     __  ______  ________   ______         __    __  __    __  _______  " << endl;
    cout << "/      |/  \\  /  |/  \\  /  | /      \\ /  |   /  |/      |/        | /      \\       /  |  /  |/  |  /  |/       \\ " << endl;
    cout << "$$$$$$/ $$  \\ $$ |$$  \\ $$ |/$$$$$$  |$$ |   $$ |$$$$$$/ $$$$$$$$/ /$$$$$$  |      $$ |  $$ |$$ |  $$ |$$$$$$$  |" << endl;
    cout << "  $$ |  $$$  \\$$ |$$$  \\$$ |$$ |  $$ |$$ |   $$ |  $$ |      /$$/  $$ |  $$ |      $$ |__$$ |$$ |  $$ |$$ |__$$ |" << endl;
    cout << "  $$ |  $$$$  $$ |$$$$  $$ |$$ |  $$ |$$  \\ /$$/   $$ |     /$$/   $$ |  $$ |      $$    $$ |$$ |  $$ |$$    $$< " << endl;
    cout << "  $$ |  $$ $$ $$ |$$ $$ $$ |$$ |  $$ | $$  /$$/    $$ |    /$$/    $$ |  $$ |      $$$$$$$$ |$$ |  $$ |$$$$$$$  |" << endl;
    cout << " _$$ |_ $$ |$$$$ |$$ |$$$$ |$$ \\__$$ |  $$ $$/    _$$ |_  /$$/____ $$ \\__$$ |      $$ |  $$ |$$ \\__$$ |$$ |__$$ |" << endl;
    cout << "/ $$   |$$ | $$$ |$$ | $$$ |$$    $$/    $$$/    / $$   |/$$      |$$    $$/       $$ |  $$ |$$    $$/ $$    $$/" << endl;
    cout << "$$$$$$/ $$/   $$/ $$/   $$/  $$$$$$/      $/     $$$$$$/ $$$$$$$$/  $$$$$$/        $$/   $$/  $$$$$$/  $$$$$$$/  " << endl;
}

// Exit Function
void exit() {
	   cout << "            $$$$$$$$\\ $$\\                           $$\\                                          " << endl;
    cout << "            \\__$$  __|$$ |                          $$ |                                         " << endl;
    cout << "               $$ |   $$$$$$$\\   $$$$$$\\  $$$$$$$\\  $$ |  $$\\  $$$$$$$\\                          " << endl;
    cout << "               $$ |   $$  __$$\\  \\____$$\\ $$  __$$\\ $$ | $$  |$$  _____|                        " << endl;
    cout << "               $$ |   $$ |  $$ | $$$$$$$ |$$ |  $$ |$$$$$$  / \\$$$$$$\\                           " << endl;
    cout << "               $$ |   $$ |  $$ |$$  __$$ |$$ |  $$ |$$  _$$<   \\____$$\\                          " << endl;
    cout << "               $$ |   $$ |  $$ |\\$$$$$$$ |$$ |  $$ |$$ | \\$$\\ $$$$$$$  |                        " << endl;
    cout << "               \\__|   \\__|  \\__| \\_______|\\__|  \\__|\\__|  \\__|\\_______/                          " << endl;
    cout << "                                                                                                 " << endl;
    cout << "                                                                                                 " << endl;
    cout << "                                                                                                 " << endl;
    cout << "$$$$$$$$\\                        $$\\    $$\\ $$\\           $$\\   $$\\     $$\\                      " << endl;
    cout << "$$  _____|                       $$ |   $$ |\\__|          \\__|  $$ |    \\__|                     " << endl;
    cout << "$$ |    $$$$$$\\   $$$$$$\\        $$ |   $$ |$$\\  $$$$$$$\\ $$\\ $$$$$$\\   $$\\ $$$$$$$\\   $$$$$$\\  " << endl;
    cout << "$$$$\\  $$  __$$\\ $$  __$$\\       \\$$\\  $$  |$$ |$$  _____|$$ |\\_$$  _|  $$ |$$  __$$\\ $$  __$$\\ " << endl;
    cout << "$$  __|$$ /  $$ |$$ |  \\__|       \\$$\\$$  / $$ |\\$$$$$$\\  $$ |  $$ |    $$ |$$ |  $$ |$$ /  $$ |" << endl;
    cout << "$$ |   $$ |  $$ |$$ |              \\$$$  /  $$ | \\____$$\\ $$ |  $$ |$$\\ $$ |$$ |  $$ |$$ |  $$ |" << endl;
    cout << "$$ |   \\$$$$$$  |$$ |               \\$  /   $$ |$$$$$$$  |$$ |  \\$$$$  |$$ |$$ |  $$ |\\$$$$$$$ |" << endl;
    cout << "\\__|    \\______/ \\__|                \\_/    \\__|\\_______/ \\__|   \\____/ \\__|\\__|  \\__| \\____$$ |" << endl;
    cout << "                                                                                      $$\\   $$ |" << endl;
    cout << "                                                                                      \\$$$$$$  |" << endl;
    cout << "                                                                                       \\______/ " << endl;
    cout << "                                                                                                 " << endl;
    cout << "                                                                                                 " << endl;
    cout << "                                                                                                 " << endl;
    cout << "                                                                                                 " << endl;

}