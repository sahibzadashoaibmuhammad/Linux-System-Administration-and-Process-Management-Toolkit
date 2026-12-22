#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <limits>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>

using namespace std;

// ============================================================================
// UTILITY & SECURITY FUNCTIONS
// ============================================================================

// Challenge Feature #4: Execution Log (Records every operation with timestamp)
void logOperation(const string& operation) {
    ofstream logFile("toolkit.log", ios::app);
    if (logFile.is_open()) {
        time_t now = time(nullptr);
        char* dt = ctime(&now);
        if (dt) {
            dt[strlen(dt) - 1] = '\0'; // Remove trailing newline
            logFile << "[" << dt << "] " << operation << "\n";
        }
        logFile.close();
    }
}

// Strict input validation for integers
int getValidatedInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        } else {
            cout << "[Error] Invalid input! Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// Restrict file operations strictly to the project's working directory
bool isSafeLocalPath(const string& path) {
    if (path.empty()) return false;
    if (path[0] == '/' || path[0] == '~') return false;
    if (path.find("..") != string::npos) return false;
    return true;
}

// Helper to run read-only shell commands via popen() for Modules 1-3
string runCommandOutput(const string& cmd) {
    string result;
    char buffer[256];
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) return "Error executing command";
    while (fgets(buffer, sizeof(buffer), pipe) != nullptr) {
        result += buffer;
    }
    pclose(pipe);
    // Trim trailing newline
    if (!result.empty() && result.back() == '\n') {
        result.pop_back();
    }
    return result;
}

// ============================================================================
// MODULE 1: SYSTEM INFORMATION AND MONITORING (10 Marks)
// ============================================================================
void module1_SystemInfo() {
    cout << "\n-------- SYSTEM INFORMATION --------\n";
    logOperation("Accessed Module 1: System Information");

    string user = runCommandOutput("whoami");
    string os = runCommandOutput("uname -s -r");
    string dateTime = runCommandOutput("date");
    string cpu = runCommandOutput("lscpu | grep 'Model name' | sed 's/Model name:[[:space:]]*//'");
    if (cpu.empty()) cpu = runCommandOutput("uname -p");
    string mem = runCommandOutput("free -h | awk '/^Mem:/ {print $3 \" / \" $2}'");
    string disk = runCommandOutput("df -h . | awk 'NR==2 {print $5 \" used (\" $3 \" / \" $2 \")\"}'");
    string uptimeStr = runCommandOutput("uptime -p");

    cout << "Username: " << user << "\n";
    cout << "Operating System: " << os << "\n";
    cout << "Current Date & Time: " << dateTime << "\n";
    cout << "CPU Information: " << cpu << "\n";
    cout << "Memory Usage: " << mem << "\n";
    cout << "Disk Usage: " << disk << "\n";
    cout << "System Uptime: " << uptimeStr << "\n";
    cout << "\nSystem information displayed successfully!\n";
}

// ============================================================================
// MODULE 2: PROCESS MONITORING AND MANAGEMENT (12 Marks)
// ============================================================================
void module2_ProcessManagement() {
    cout << "\n-------- PROCESS MONITORING --------\n";
    cout << "1. Display Running Processes\n";
    cout << "2. Search for a Process by Name\n";
    cout << "3. Terminate a Process by PID\n";
    int choice = getValidatedInt("Enter choice: ");

    if (choice == 1) {
        logOperation("Module 2: Displayed running processes");
        cout << "\n--- Active Processes (Top 15) ---\n";
        system("ps -e -o pid,comm,%cpu,%mem | head -n 16");
    } else if (choice == 2) {
        string procName;
        cout << "Enter process name: ";
        getline(cin, procName);
        logOperation("Module 2: Searched for process '" + procName + "'");

        string cmd = "pgrep -x \"" + procName + "\"";
        string pids = runCommandOutput(cmd);
        if (pids.empty()) {
            cout << "[Info] Process '" << procName << "' not found.\n";
        } else {
            cout << "Process Found!\n";
            cout << "Process ID(s):\n" << pids << "\n";
        }
    } else if (choice == 3) {
        int pid = getValidatedInt("Enter Process ID (PID) to terminate: ");
        if (pid <= 1 || pid == getpid()) {
            cout << "[Error] Cannot terminate system init process or this toolkit itself!\n";
            return;
        }
        // Using POSIX kill() system call directly
        if (kill(pid, SIGTERM) == 0) {
            cout << "[Success] Signal SIGTERM sent to Process ID " << pid << ".\n";
            logOperation("Module 2: Terminated PID " + to_string(pid));
        } else {
            perror("[Error] Failed to terminate process");
            logOperation("Module 2: Failed to terminate PID " + to_string(pid));
        }
    } else {
        cout << "[Error] Invalid submenu choice.\n";
    }
}

// ============================================================================
// MODULE 3: FILE AND DIRECTORY MANAGEMENT (10 Marks)
// ============================================================================
void module3_FileManagement() {
    cout << "\n-------- FILE MANAGEMENT --------\n";
    cout << "1. Create File\n";
    cout << "2. Create Directory\n";
    cout << "3. Copy File\n";
    cout << "4. Rename / Move File\n";
    cout << "5. Delete File\n";
    cout << "6. List Directory Contents\n";
    cout << "7. Display File Information (stat)\n";
    int choice = getValidatedInt("Enter choice: ");

    string name1, name2;
    struct stat st;

    switch (choice) {
        case 1: {
            cout << "Enter file name: ";
            getline(cin, name1);
            if (!isSafeLocalPath(name1)) {
                cout << "[Error] Path must stay inside the current working directory!\n";
                return;
            }
            if (stat(name1.c_str(), &st) == 0) {
                cout << "[Error] File '" << name1 << "' already exists!\n";
                return;
            }
            ofstream file(name1);
            if (file.is_open()) {
                file << "Created by Linux System Administration Toolkit.\n";
                file.close();
                cout << "File created successfully!\n";
                logOperation("Module 3: Created file " + name1);
            } else {
                cout << "[Error] Could not create file.\n";
            }
            break;
        }
        case 2: {
            cout << "Enter directory name: ";
            getline(cin, name1);
            if (!isSafeLocalPath(name1)) {
                cout << "[Error] Path must stay inside the current working directory!\n";
                return;
            }
            if (stat(name1.c_str(), &st) == 0) {
                cout << "[Error] Directory '" << name1 << "' already exists!\n";
                return;
            }
            if (mkdir(name1.c_str(), 0755) == 0) {
                cout << "Directory '" << name1 << "' created successfully!\n";
                logOperation("Module 3: Created directory " + name1);
            } else {
                perror("[Error] mkdir failed");
            }
            break;
        }
        case 3: {
            cout << "Enter source file name: ";
            getline(cin, name1);
            cout << "Enter destination file name: ";
            getline(cin, name2);
            if (!isSafeLocalPath(name1) || !isSafeLocalPath(name2)) {
                cout << "[Error] Paths must stay inside the current working directory!\n";
                return;
            }
            if (stat(name1.c_str(), &st) != 0) {
                cout << "[Error] Source file '" << name1 << "' does not exist!\n";
                return;
            }
            ifstream src(name1, ios::binary);
            ofstream dst(name2, ios::binary);
            if (src && dst) {
                dst << src.rdbuf();
                cout << "File copied successfully!\n";
                logOperation("Module 3: Copied " + name1 + " to " + name2);
            } else {
                cout << "[Error] Copy operation failed.\n";
            }
            break;
        }
        case 4: {
            cout << "Enter current file name: ";
            getline(cin, name1);
            cout << "Enter new file name/path: ";
            getline(cin, name2);
            if (!isSafeLocalPath(name1) || !isSafeLocalPath(name2)) {
                cout << "[Error] Paths must stay inside the current working directory!\n";
                return;
            }
            if (stat(name1.c_str(), &st) != 0) {
                cout << "[Error] File '" << name1 << "' does not exist!\n";
                return;
            }
            if (rename(name1.c_str(), name2.c_str()) == 0) {
                cout << "File renamed/moved successfully!\n";
                logOperation("Module 3: Renamed " + name1 + " to " + name2);
            } else {
                perror("[Error] Rename failed");
            }
            break;
        }
        case 5: {
            cout << "Enter file name to delete: ";
            getline(cin, name1);
            if (!isSafeLocalPath(name1)) {
                cout << "[Error] Path must stay inside the current working directory!\n";
                return;
            }
            if (stat(name1.c_str(), &st) != 0) {
                cout << "[Error] File '" << name1 << "' does not exist!\n";
                return;
            }
            if (remove(name1.c_str()) == 0) {
                cout << "File deleted successfully!\n";
                logOperation("Module 3: Deleted file " + name1);
            } else {
                perror("[Error] Delete failed");
            }
            break;
        }
        case 6: {
            cout << "\n--- Directory Contents ---\n";
            system("ls -la");
            logOperation("Module 3: Listed directory contents");
            break;
        }
        case 7: {
            cout << "Enter file name to inspect: ";
            getline(cin, name1);
            if (!isSafeLocalPath(name1)) {
                cout << "[Error] Path must stay inside the current working directory!\n";
                return;
            }
            if (stat(name1.c_str(), &st) != 0) {
                cout << "[Error] File '" << name1 << "' not found!\n";
                return;
            }
            cout << "\n--- File Information (" << name1 << ") ---\n";
            cout << "Size: " << st.st_size << " bytes\n";
            cout << "Inode: " << st.st_ino << "\n";
            cout << "Permissions (Octal): " << oct << (st.st_mode & 0777) << dec << "\n";
            cout << "Last Modified: " << ctime(&st.st_mtime);
            logOperation("Module 3: Inspected stat for " + name1);
            break;
        }
        default:
            cout << "[Error] Invalid choice.\n";
    }
}

// ============================================================================
// MODULE 4: PROCESS CREATION USING fork() (15 Marks)
// ============================================================================
void module4_ProcessCreation() {
    cout << "\n-------- PROCESS CREATION --------\n";
    cout << "Creating child processes...\n";
    cout << "Parent PID: " << getpid() << "\n\n";
    logOperation("Module 4: Created multiple child processes using fork()");

    // Create Child 1
    pid_t pid1 = fork();
    if (pid1 < 0) {
        perror("[Error] fork() for Child 1 failed");
        return;
    } else if (pid1 == 0) {
        // Child 1 Task: Calculate sum of numbers 1 to 100
        int sum = 0;
        for (int i = 1; i <= 100; ++i) sum += i;
        cout << "Child 1 PID: " << getpid() << " (Parent PID: " << getppid() << ")\n";
        cout << "Child 1 Task: Calculated sum(1..100) = " << sum << "\n";
        cout << "Child 1: Task completed.\n\n";
        _exit(0);
    }

    // Create Child 2 (only executed by Parent)
    pid_t pid2 = fork();
    if (pid2 < 0) {
        perror("[Error] fork() for Child 2 failed");
        return;
    } else if (pid2 == 0) {
        // Child 2 Task: Calculate factorial of 6
        int fact = 1;
        for (int i = 1; i <= 6; ++i) fact *= i;
        sleep(1); // Slight delay to clearly show separate execution
        cout << "Child 2 PID: " << getpid() << " (Parent PID: " << getppid() << ")\n";
        cout << "Child 2 Task: Calculated 6! = " << fact << "\n";
        cout << "Child 2: Task completed.\n\n";
        _exit(0);
    }

    // Parent Task: Wait for both children and perform parent work
    cout << "Parent Task: Waiting for Child 1 (" << pid1 << ") and Child 2 (" << pid2 << ")...\n\n";
    waitpid(pid1, nullptr, 0);
    waitpid(pid2, nullptr, 0);
    cout << "Parent: Both child processes completed.\n";
}

// ============================================================================
// MODULE 5: PROCESS EXECUTION USING exec() (10 Marks)
// ============================================================================
void module5_ProcessExecution() {
    cout << "\n-------- PROCESS EXECUTION --------\n";
    cout << "1. Execute valid external program (./helper)\n";
    cout << "2. Demonstrate exec() failure handling (invalid binary)\n";
    int choice = getValidatedInt("Enter choice: ");
    logOperation("Module 5: Demonstrated exec() system call");

    pid_t pid = fork();
    if (pid < 0) {
        perror("[Error] fork() failed");
        return;
    } else if (pid == 0) {
        cout << "Before exec() call\n";
        cout << "Executing another program...\n";

        if (choice == 1) {
            execl("./helper", "helper", "Module5_Demo", (char*)nullptr);
        } else {
            execl("./non_existent_program", "non_existent_program", (char*)nullptr);
        }

        // Code below ONLY runs if exec() fails!
        perror("[Error] exec() failed");
        _exit(1);
    } else {
        int status;
        waitpid(pid, &status, 0);
        if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            cout << "Execution completed.\n";
        } else {
            cout << "Child process reported an execution failure.\n";
        }

        cout << "\n[OS Concept Explanation]:\n";
        cout << "Why statements placed after a successful exec() call do NOT execute:\n";
        cout << "-> exec() completely replaces the current process's memory space (code, data,\n";
        cout << "   heap, and stack) with the new program's executable image. Since the original\n";
        cout << "   program instructions no longer exist in that process's memory, control never\n";
        cout << "   returns to the lines after exec() unless exec() fails.\n";
    }
}

// ============================================================================
// MODULE 6: PROCESS TERMINATION AND SYNCHRONIZATION (15 Marks)
// ============================================================================
void module6_Synchronization() {
    cout << "\n-------- PROCESS SYNCHRONIZATION & TERMINATION --------\n";
    cout << "1. Normal Synchronization (wait / waitpid with exit(0) and exit(1))\n";
    cout << "2. Demonstrate Zombie Process\n";
    cout << "3. Demonstrate Orphan Process\n";
    int choice = getValidatedInt("Enter choice: ");
    logOperation("Module 6: Process synchronization demo option " + to_string(choice));

    if (choice == 1) {
        int exitChoice = getValidatedInt("Simulate child success (0) or error (1)? Enter 0 or 1: ");
        pid_t pid = fork();
        if (pid == 0) {
            cout << "Parent: Waiting for child...\n";
            cout << "Child (PID " << getpid() << "): Performing task...\n";
            sleep(1);
            cout << "Child: Task completed.\n";
            cout << "Child: Terminating with exit(" << (exitChoice == 0 ? 0 : 1) << ").\n";
            _exit(exitChoice == 0 ? 0 : 1);
        } else if (pid > 0) {
            int status;
            waitpid(pid, &status, 0);
            cout << "Parent: Child process finished.\n";
            if (WIFEXITED(status)) {
                cout << "Child Exit Status: " << WEXITSTATUS(status) << "\n";
            }
        }
    } else if (choice == 2) {
        // Zombie Process: Child exits immediately, Parent sleeps without calling wait()
        pid_t pid = fork();
        if (pid == 0) {
            cout << "[Child PID " << getpid() << "] Exiting immediately to become a Zombie...\n";
            _exit(0);
        } else if (pid > 0) {
            cout << "[Parent PID " << getpid() << "] Sleeping 3 seconds WITHOUT calling wait()...\n";
            sleep(1);
            cout << "--- Checking process table for Zombie (State 'Z' / <defunct>) ---\n";
            string cmd = "ps -o pid,ppid,state,comm -p " + to_string(pid);
            system(cmd.c_str());
            sleep(2);
            waitpid(pid, nullptr, 0); // Reap the zombie so system stays clean
            cout << "[Parent] Called waitpid() now. Zombie process reaped and cleaned up.\n";
        }
    } else if (choice == 3) {
        // Orphan Process: Intermediate parent spawns grandchild and exits immediately
        pid_t pid = fork();
        if (pid == 0) {
            pid_t grandChild = fork();
            if (grandChild == 0) {
                cout << "[Child PID " << getpid() << "] Original Parent PID: " << getppid() << "\n";
                sleep(2); // Wait for intermediate parent to die
                cout << "[Orphan Child PID " << getpid() << "] Adopted by new Parent PID: " << getppid() << " (init/systemd)!\n";
                _exit(0);
            } else {
                cout << "[Intermediate Parent PID " << getpid() << "] Terminating early while child still runs...\n";
                _exit(0);
            }
        } else if (pid > 0) {
            waitpid(pid, nullptr, 0); // Wait for intermediate parent to exit
            sleep(3); // Wait for orphan output to finish cleanly before showing menu
        }
    } else {
        cout << "[Error] Invalid choice.\n";
        return;
    }

    cout << "\n[OS Concept Explanation]:\n";
    cout << "1. Normal Termination: Child finishes via exit() and parent collects its exit status via wait()/waitpid().\n";
    cout << "2. Zombie Process: Child has terminated, but its entry remains in the process table (state 'Z') because\n";
    cout << "   the parent has not yet called wait() to read its exit status.\n";
    cout << "3. Orphan Process: Parent terminates before the child finishes; the Linux kernel immediately re-parents\n";
    cout << "   the running child to PID 1 (systemd/init), which adopts it and cleans it up upon completion.\n";
}

// ============================================================================
// MODULE 7: FILE PERMISSIONS MANAGEMENT (8 Marks)
// ============================================================================
void module7_FilePermissions() {
    cout << "\n-------- FILE PERMISSIONS --------\n";
    string filename;
    cout << "Enter file name: ";
    getline(cin, filename);

    if (!isSafeLocalPath(filename)) {
        cout << "[Error] Path must stay inside the current working directory!\n";
        return;
    }

    struct stat st;
    if (stat(filename.c_str(), &st) != 0) {
        cout << "[Error] File '" << filename << "' does not exist!\n";
        return;
    }

    int currentPerms = st.st_mode & 0777;
    cout << "Current Permissions: " << oct << currentPerms << dec << "\n";
    cout << "Common presets: 755 (rwxr-xr-x), 644 (rw-r--r--), 700 (rwx------)\n";

    string permStr;
    cout << "Enter new permissions (e.g., 755, 644, 700): ";
    getline(cin, permStr);

    // Validate 3-digit octal string
    if (permStr.length() != 3 ||
        permStr[0] < '0' || permStr[0] > '7' ||
        permStr[1] < '0' || permStr[1] > '7' ||
        permStr[2] < '0' || permStr[2] > '7') {
        cout << "[Error] Invalid octal permission format! Use 3 digits between 0 and 7 (e.g., 755).\n";
        return;
    }

    mode_t newMode = strtol(permStr.c_str(), nullptr, 8);
    if (chmod(filename.c_str(), newMode) == 0) {
        stat(filename.c_str(), &st);
        cout << "Permissions updated successfully!\n";
        cout << "New Permissions: " << oct << (st.st_mode & 0777) << dec << "\n";
        logOperation("Module 7: Changed permissions of " + filename + " to " + permStr);
    } else {
        perror("[Error] Failed to change permissions");
    }

    cout << "\n[Permission Bits Explanation]:\n";
    cout << "-> Read (r = 4): View file contents or list directory contents.\n";
    cout << "-> Write (w = 2): Modify file contents or add/remove files in a directory.\n";
    cout << "-> Execute (x = 1): Run a file as a program/script or enter (cd) a directory.\n";
}

// ============================================================================
// OPTION 8: ADVANCED CHALLENGE FEATURES & INTEGRATION CHALLENGE (13 Marks)
// ============================================================================

// Challenge Feature #5: Permission Analyzer
void challenge_PermissionAnalyzer() {
    cout << "\n-------- CHALLENGE FEATURE: PERMISSION ANALYZER --------\n";
    string filename;
    cout << "Enter file name to analyze: ";
    getline(cin, filename);

    if (!isSafeLocalPath(filename)) {
        cout << "[Error] Path must stay inside the current working directory!\n";
        return;
    }

    struct stat st;
    if (stat(filename.c_str(), &st) != 0) {
        cout << "[Error] File not found!\n";
        return;
    }

    mode_t m = st.st_mode;
    cout << "File: " << filename << " (Octal: " << oct << (m & 0777) << dec << ")\n";
    cout << "Owner : Read=" << ((m & S_IRUSR) ? "Yes" : "No")
         << ", Write=" << ((m & S_IWUSR) ? "Yes" : "No")
         << ", Execute=" << ((m & S_IXUSR) ? "Yes" : "No") << "\n";
    cout << "Group : Read=" << ((m & S_IRGRP) ? "Yes" : "No")
         << ", Write=" << ((m & S_IWGRP) ? "Yes" : "No")
         << ", Execute=" << ((m & S_IXGRP) ? "Yes" : "No") << "\n";
    cout << "Others: Read=" << ((m & S_IROTH) ? "Yes" : "No")
         << ", Write=" << ((m & S_IWOTH) ? "Yes" : "No")
         << ", Execute=" << ((m & S_IXOTH) ? "Yes" : "No") << "\n";
    logOperation("Challenge Feature: Analyzed permissions for " + filename);
}

// Challenge Feature #4 Viewer: Display Execution Log
void challenge_ViewExecutionLog() {
    cout << "\n-------- CHALLENGE FEATURE: EXECUTION LOG --------\n";
    ifstream logFile("toolkit.log");
    if (!logFile.is_open()) {
        cout << "No log entries found yet.\n";
        return;
    }
    string line;
    while (getline(logFile, line)) {
        cout << line << "\n";
    }
    logFile.close();
}

// Integration Challenge: Student File Processing System (5 Marks)
void integrationChallenge_StudentSystem() {
    cout << "\n-------- INTEGRATION CHALLENGE: STUDENT FILE PROCESSING SYSTEM --------\n";
    logOperation("Started Integration Challenge: Student File Processing System");

    // Step 1: Create directory StudentRecords
    struct stat st;
    if (stat("StudentRecords", &st) != 0) {
        if (mkdir("StudentRecords", 0755) != 0) {
            perror("[Error] Step 1 failed");
            return;
        }
    }
    cout << "[Step 1] Directory 'StudentRecords' ready.\n";

    // Step 2: Create student.txt inside StudentRecords
    string filePath = "StudentRecords/student.txt";
    ofstream outFile(filePath);
    if (!outFile.is_open()) {
        cout << "[Error] Step 2 failed: Could not create student.txt\n";
        return;
    }
    outFile << "Student Name: Ali Khan\nRoll No: CS-101\nStatus: Active\n";
    outFile.close();
    cout << "[Step 2] File '" << filePath << "' created.\n";

    // Step 3: Set file permission to 644
    if (chmod(filePath.c_str(), 0644) == 0) {
        cout << "[Step 3] Permissions on '" << filePath << "' set to 644.\n";
    } else {
        perror("[Error] Step 3 failed");
        return;
    }

    // Step 4 & 5: fork() child process and execute external program using exec()
    cout << "[Step 4] Forking child process to process student record...\n";
    pid_t pid = fork();
    if (pid < 0) {
        perror("[Error] fork() failed");
        return;
    } else if (pid == 0) {
        cout << "[Step 5] Child (PID " << getpid() << ") executing helper program via execl()...\n";
        execl("./helper", "helper", filePath.c_str(), (char*)nullptr);
        perror("[Error] execl() failed");
        _exit(1);
    } else {
        // Step 6: Parent waits for child using waitpid()
        cout << "[Step 6] Parent (PID " << getpid() << ") waiting for child (PID " << pid << ")...\n";
        int status;
        waitpid(pid, &status, 0);

        // Step 7: Display final process status
        if (WIFEXITED(status)) {
            cout << "[Step 7] Child finished with final exit status: " << WEXITSTATUS(status) << "\n";
        }

        // Step 8: Create a backup of the student file
        string backupPath = "StudentRecords/student_backup.txt";
        ifstream src(filePath, ios::binary);
        ofstream dst(backupPath, ios::binary);
        if (src && dst) {
            dst << src.rdbuf();
            cout << "[Step 8] Backup created successfully at '" << backupPath << "'.\n";
            logOperation("Completed Integration Challenge successfully");
        } else {
            cout << "[Error] Step 8 failed: Could not create backup.\n";
        }
    }
}

void module8_AdvancedFeatures() {
    cout << "\n-------- ADVANCED FEATURES & INTEGRATION --------\n";
    cout << "1. [Challenge #4] View Execution Log (toolkit.log)\n";
    cout << "2. [Challenge #5] File Permission Analyzer\n";
    cout << "3. [Integration Challenge] Student File Processing System\n";
    int choice = getValidatedInt("Enter choice: ");

    switch (choice) {
        case 1:
            challenge_ViewExecutionLog();
            break;
        case 2:
            challenge_PermissionAnalyzer();
            break;
        case 3:
            integrationChallenge_StudentSystem();
            break;
        default:
            cout << "[Error] Invalid choice.\n";
    }
}

// ============================================================================
// MAIN APPLICATION LOOP
// ============================================================================
int main() {
    logOperation("Application started");
    int choice;

    while (true) {
        cout << "\n========================================\n";
        cout << " LINUX SYSTEM ADMINISTRATION TOOLKIT\n";
        cout << "========================================\n";
        cout << "1. System Information\n";
        cout << "2. Process Monitoring\n";
        cout << "3. File and Directory Management\n";
        cout << "4. Process Creation (fork)\n";
        cout << "5. Process Execution (exec)\n";
        cout << "6. Process Termination and Synchronization\n";
        cout << "7. File Permissions Management\n";
        cout << "8. Advanced Features\n";
        cout << "9. Exit\n";

        choice = getValidatedInt("Enter your choice: ");

        switch (choice) {
            case 1: module1_SystemInfo(); break;
            case 2: module2_ProcessManagement(); break;
            case 3: module3_FileManagement(); break;
            case 4: module4_ProcessCreation(); break;
            case 5: module5_ProcessExecution(); break;
            case 6: module6_Synchronization(); break;
            case 7: module7_FilePermissions(); break;
            case 8: module8_AdvancedFeatures(); break;
            case 9:
                logOperation("Application exited normally");
                cout << "Exiting Linux System Administration Toolkit. Goodbye!\n";
                return 0;
            default:
                cout << "[Error] Invalid choice! Please select an option between 1 and 9.\n";
        }
    }
}
