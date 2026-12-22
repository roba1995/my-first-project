#include <iostream>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

// ----------------- STRUCT -----------------
struct Patient {
    int id;
    string name;
    int age;
    string disease;
};

// ----------------- CLASS -----------------
class PatientManagementSystem {
private:
    vector<Patient> patients;

    // Validate integer input
    int getValidInt(const string& message) {
        int value;
        while (true) {
            cout << message;
            cin >> value;

            if (cin.fail()) {
                cout << "❌ Invalid input! Enter a number.\n";
                cin.clear();
                cin.ignore(1000, '\n');
            } else {
                cin.ignore(1000, '\n');
                return value;
            }
        }
    }

    // Check if string contains numbers
    bool hasNumber(const string& s) {
        for (char c : s)
            if (isdigit(c)) return true;
        return false;
    }

    // Validate name input
    string getValidName(const string& message) {
        string name;
        while (true) {
            cout << message;
            getline(cin, name);

            if (name.empty() || hasNumber(name))
                cout << "❌ Name cannot be empty or contain numbers.\n";
            else
                return name;
        }
    }

    string getStringInput(const string& message) {
        string input;
        cout << message;
        getline(cin, input);
        return input;
    }

public:
    // Add patient
    void addPatient() {
        Patient p;
        p.id = getValidInt("Enter Patient ID: ");
        p.name = getValidName("Enter Name: ");
        p.age = getValidInt("Enter Age: ");
        p.disease = getStringInput("Enter Disease: ");

        patients.push_back(p);
        cout << "✅ Patient added successfully!\n";
    }

    // View all patients
    void viewPatients() {
        if (patients.empty()) {
            cout << "No patient records found.\n";
            return;
        }

        for (size_t i = 0; i < patients.size(); i++) {
            cout << "\nPatient " << i + 1 << endl;
            cout << "ID: " << patients[i].id << endl;
            cout << "Name: " << patients[i].name << endl;
            cout << "Age: " << patients[i].age << endl;
            cout << "Disease: " << patients[i].disease << endl;
        }
    }

    // Search patient by ID
    void searchPatient() {
        int id = getValidInt("Enter Patient ID to search: ");

        for (const auto& p : patients) {
            if (p.id == id) {
                cout << "✅ Patient Found!\n";
                cout << "Name: " << p.name << endl;
                cout << "Age: " << p.age << endl;
                cout << "Disease: " << p.disease << endl;
                return;
            }
        }
        cout << "❌ Patient not found.\n";
    }

    // Update patient
    void updatePatient() {
        int id = getValidInt("Enter Patient ID to update: ");

        for (auto& p : patients) {
            if (p.id == id) {
                p.name = getValidName("Enter New Name: ");
                p.age = getValidInt("Enter New Age: ");
                p.disease = getStringInput("Enter New Disease: ");
                cout << "✅ Patient updated successfully.\n";
                return;
            }
        }
        cout << "❌ Patient not found.\n";
    }

    // Delete patient
    void deletePatient() {
        int id = getValidInt("Enter Patient ID to delete: ");

        for (auto it = patients.begin(); it != patients.end(); ++it) {
            if (it->id == id) {
                patients.erase(it);
                cout << "✅ Patient deleted successfully.\n";
                return;
            }
        }
        cout << "❌ Patient not found.\n";
    }

    void countPatients() {
        cout << "Total number of patients: " << patients.size() << endl;
    }

    void clearAllPatients() {
        patients.clear();
        cout << "✅ All patient records cleared.\n";
    }

    void menu() {
        cout << "\n--- Patient Management System ---\n";
        cout << "1. Add Patient\n";
        cout << "2. View Patients\n";
        cout << "3. Search Patient\n";
        cout << "4. Update Patient\n";
        cout << "5. Delete Patient\n";
        cout << "6. Count Patients\n";
        cout << "7. Clear All Records\n";
        cout << "8. Exit\n";
    }

    void run() {
        int choice;
        do {
            menu();
            choice = getValidInt("Enter your choice: ");

            switch (choice) {
                case 1: addPatient(); break;
                case 2: viewPatients(); break;
                case 3: searchPatient(); break;
                case 4: updatePatient(); break;
                case 5: deletePatient(); break;
                case 6: countPatients(); break;
                case 7: clearAllPatients(); break;
                case 8: cout << "Exiting program...\n"; break;
                default: cout << "❌ Invalid choice!\n";
            }
        } while (choice != 8);
    }
};

// ----------------- MAIN -----------------
int main() {
    PatientManagementSystem system;
    system.run();
    return 0;
}
