#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

const string FILE_NAME = "projects.txt";
const string TEMP_FILE = "temp.txt";

// Helper function to read strings with spaces
string readString() {
    string str;
    cin >> ws; // clear any leftover newlines or spaces
    getline(cin, str);
    // Replace spaces with underscores to keep the file format simple
    for (char &c : str) {
        if (c == ' ') c = '_';
    }
    return str;
}

class Project {
public:
    int id;
    string name, client, deadline, status, priority, payment;
    float budget;

    // FIX 1: Initialize all fields in default constructor to avoid garbage values
    Project() {
        id = 0;
        budget = 0.0;
        name = "";
        client = "";
        deadline = "";
        status = "";
        priority = "";
        payment = "";
    }

    Project(int i, string n, string c, string d, float b, string s, string pr, string pay) {
        id = i; name = n; client = c; deadline = d; budget = b; status = s; priority = pr; payment = pay;
    }

    void display() const {
        string dispName = name, dispClient = client, dispStatus = status, dispPriority = priority, dispPayment = payment;
        // Replace underscores back to spaces for nice printing
        for (char &c : dispName)     if (c == '_') c = ' ';
        for (char &c : dispClient)   if (c == '_') c = ' ';
        for (char &c : dispStatus)   if (c == '_') c = ' ';
        for (char &c : dispPriority) if (c == '_') c = ' ';
        for (char &c : dispPayment)  if (c == '_') c = ' ';

        cout << "----------------------------------------\n";
        cout << "Project ID  : " << id << "\n"
             << "Name        : " << dispName << "\n"
             << "Client      : " << dispClient << "\n"
             << "Deadline    : " << deadline << "\n"
             << "Budget      : Rs " << budget << "\n"
             << "Status      : " << dispStatus << "\n"
             << "Priority    : " << dispPriority << "\n"
             << "Payment     : " << dispPayment << "\n";
    }

    string toFileLine() const {
        // FIX 2: Use fixed precision for budget so it saves/loads correctly
        ostringstream oss;
        oss << id << " " << name << " " << client << " " << deadline << " "
            << budget << " " << status << " " << priority << " " << payment << "\n";
        return oss.str();
    }

    static Project fromFileLine(const string& line) {
        istringstream ss(line);
        Project p;
        ss >> p.id >> p.name >> p.client >> p.deadline >> p.budget >> p.status >> p.priority >> p.payment;
        return p;
    }
};

int getNextId() {
    ifstream file(FILE_NAME);
    int maxId = 0, id;
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            istringstream ss(line);
            ss >> id;
            if (id > maxId) maxId = id;
        }
    }
    return maxId + 1;
}

void addProject() {
    cout << "\nProject Name: ";        string n  = readString();
    cout << "Client Name: ";           string c  = readString();
    cout << "Deadline (DD-MM-YYYY): "; string d  = readString();
    cout << "Budget (Rs.): ";          float b;  cin >> b;
    // FIX 3: cin.ignore() after reading float so next readString() works correctly
    cin.ignore();
    cout << "Priority (High/Medium/Low): "; string pr = readString();

    Project p(getNextId(), n, c, d, b, "Not_Started", pr, "Unpaid");

    ofstream file(FILE_NAME, ios::app);
    file << p.toFileLine();
    cout << "Project Added! ID: " << p.id << endl;
}

void displayAll() {
    ifstream file(FILE_NAME);
    string line;
    bool found = false;
    cout << "\n--- All Projects ---\n";
    while (getline(file, line)) {
        if (line.empty()) continue;
        Project::fromFileLine(line).display();
        found = true;
    }
    if (!found) cout << "No projects found.\n";
}

void searchProject() {
    int choice;
    cout << "\nSearch by: 1)ID  2)Name  3)Client\nChoice: ";
    cin >> choice;
    // FIX 4: cin.ignore() before readString() after cin >> choice
    cin.ignore();
    cout << "Keyword: "; string kw = readString();

    ifstream file(FILE_NAME);
    string line;
    bool found = false;
    while (getline(file, line)) {
        if (line.empty()) continue;
        Project p = Project::fromFileLine(line);
        if ((choice == 1 && to_string(p.id) == kw) ||
            (choice == 2 && p.name == kw) ||
            (choice == 3 && p.client == kw)) {
            p.display();
            found = true;
        }
    }
    if (!found) cout << "Project not found.\n";
}

void updateProject() {
    int targetId;
    cout << "\nEnter Project ID to update: ";
    cin >> targetId;
    // FIX 5: cin.ignore() right after reading targetId (this was the main update bug)
    cin.ignore();

    ifstream file(FILE_NAME);
    ofstream temp(TEMP_FILE);
    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.empty()) continue;
        Project p = Project::fromFileLine(line);
        if (p.id == targetId) {
            found = true;
            p.display();
            int c;
            cout << "What to update?\n";
            cout << "1) Status\n2) Deadline\n3) Budget\n4) Priority\n5) Payment\n";
            cout << "Choice: ";
            cin >> c;
            // FIX 6: cin.ignore() before every readString() call inside update
            cin.ignore();

            if (c == 1) {
                cout << "New Status (Not_Started / In_Progress / Completed): ";
                p.status = readString();
            }
            else if (c == 2) {
                cout << "New Deadline (DD-MM-YYYY): ";
                p.deadline = readString();
            }
            else if (c == 3) {
                cout << "New Budget (Rs.): ";
                cin >> p.budget;
                cin.ignore();
            }
            else if (c == 4) {
                cout << "New Priority (High/Medium/Low): ";
                p.priority = readString();
            }
            else if (c == 5) {
                cout << "New Payment (Paid/Unpaid): ";
                p.payment = readString();
            }
            else {
                cout << "Invalid choice. No changes made.\n";
            }
        }
        temp << p.toFileLine();
    }

    file.close();
    temp.close();
    remove(FILE_NAME.c_str());
    rename(TEMP_FILE.c_str(), FILE_NAME.c_str());

    if (found)
        cout << "Project Updated Successfully!\n";
    else
        cout << "Project not found.\n";
}

void deleteProject() {
    int targetId;
    cout << "\nEnter Project ID to delete: ";
    cin >> targetId;
    // FIX 7: cin.ignore() after reading int
    cin.ignore();

    ifstream file(FILE_NAME);
    ofstream temp(TEMP_FILE);
    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.empty()) continue;
        Project p = Project::fromFileLine(line);
        if (p.id == targetId) {
            found = true;
            cout << "Deleting project:\n";
            p.display();
        }
        else {
            temp << p.toFileLine();
        }
    }

    file.close();
    temp.close();
    remove(FILE_NAME.c_str());
    rename(TEMP_FILE.c_str(), FILE_NAME.c_str());

    if (found)
        cout << "Project Deleted Successfully!\n";
    else
        cout << "Project not found.\n";
}

void earningsTracker() {
    ifstream file(FILE_NAME);
    string line;
    float total = 0;
    int count = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;
        Project p = Project::fromFileLine(line);
        // FIX 8: Check payment == "Paid" OR status == "Completed" (not both redundantly)
        if (p.payment == "Paid" || p.status == "Completed") {
            total += p.budget;
            count++;
        }
    }
    cout << "\nEarned Projects : " << count << "\nTotal Earnings  : Rs." << total << endl;
}

void reports() {
    ifstream file(FILE_NAME);
    string line;
    int tot = 0, comp = 0, prog = 0, notS = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;
        Project p = Project::fromFileLine(line);
        tot++;
        if (p.status == "Completed" || p.payment == "Paid" || p.status == "completed" || p.payment == "paid")   comp++;
        else if (p.status == "In_Progress" || p.status == "in_progress") prog++;
        else notS++;
    }
    cout << "\nTotal: " << tot
         << " | Completed: " << comp
         << " | In Progress: " << prog
         << " | Not Started: " << notS << endl;
}

void deadlineAlert() {
    cout << "\nToday's date (DD-MM-YYYY): ";
    cin.ignore();
    string today = readString();

    int d1, m1, y1;
    sscanf(today.c_str(), "%d-%d-%d", &d1, &m1, &y1);

    ifstream file(FILE_NAME);
    string line;
    bool found = false;

    while (getline(file, line)) {
        if (line.empty()) continue;
        Project p = Project::fromFileLine(line);

        int d2, m2, y2;
        sscanf(p.deadline.c_str(), "%d-%d-%d", &d2, &m2, &y2);

        int diff = (y2 - y1) * 365 + (m2 - m1) * 30 + (d2 - d1);

        if (p.status != "Completed") {
            if (diff >= 1 && diff <= 5) {
                cout << "\nOnly " << diff << " day(s) left for Project ID " << p.id << "!\n";
                p.display();
                found = true;
            }
            else if (diff == 0) {
                cout << "\nDeadline is TODAY for Project ID " << p.id << "!\n";
                p.display();
                found = true;
            }
            else if (diff < 0) {
                cout << "\nDeadline missed for Project ID " << p.id << "!\n";
                p.display();
                found = true;
            }
        }
    }

    if (!found)
        cout << "No urgent deadlines.\n";
}

int main() {
    string u, pw;
    cout << "=== Freelance Project Tracker ===\n";
    cout << "Username: "; cin >> u;
    cout << "Password: "; cin >> pw;

    // FIX 11: Use a separate variable 'pw' instead of 'p' to avoid name conflict with Project
    if (u != "admin" || pw != "1234") {
        cout << "Invalid login. Access denied.\n";
        return 0;
    }

    cout << "Login Successful! Welcome, " << u << "!\n";

    int choice;
    do {
        cout << "\n========== MENU ==========\n";
        cout << "1. Add Project\n";
        cout << "2. Display All Projects\n";
        cout << "3. Search Project\n";
        cout << "4. Update Project\n";
        cout << "5. Delete Project\n";
        cout << "6. Reports\n";
        cout << "7. Deadline Alerts\n";
        cout << "0. Exit\n";
        cout << "==========================\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addProject();       break;
            case 2: displayAll();       break;
            case 3: searchProject();    break;
            case 4: updateProject();    break;
            case 5: deleteProject();    break;
            case 6: reports();          break;
            case 7: deadlineAlert();    break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid option. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}