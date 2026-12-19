#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include "model.h"

using namespace std;

// Smart Campus Parking & Permit Management System
// Main interactive application. Uses the classes defined in model.h.

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Please enter a valid number.\n";
        clearInput();
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            clearInput();
            return value;
        }
        cout << "Please enter a valid amount.\n";
        clearInput();
    }
}

string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.get();
}

int findVehicle(const vector<Vehicle>& vehicles, int id) {
    for (int i = 0; i < static_cast<int>(vehicles.size()); ++i)
        if (vehicles[i].getVehicleId() == id) return i;
    return -1;
}

int findPermit(const vector<Permit>& permits, int id) {
    for (int i = 0; i < static_cast<int>(permits.size()); ++i)
        if (permits[i].getPermitId() == id) return i;
    return -1;
}

void listVehicles(const vector<Vehicle>& vehicles) {
    cout << "\n--- Registered Vehicles ---\n";
    if (vehicles.empty()) {
        cout << "No vehicles registered.\n";
        return;
    }
    for (const Vehicle& v : vehicles) {
        cout << "Vehicle ID: " << v.getVehicleId() << '\n';
        v.display();
        cout << "-------------------------\n";
    }
}

void registerVehicle(vector<Vehicle>& vehicles, int& nextVehicleId) {
    cout << "\n--- Register Vehicle ---\n";
    string plate = readText("Plate number: ");
    string model = readText("Vehicle model: ");
    int ownerId = readInt("Owner user ID: ");

    if (plate.empty() || model.empty()) {
        cout << "Plate number and model cannot be empty.\n";
        return;
    }

    for (const Vehicle& v : vehicles) {
        if (v.getPlateNumber() == plate) {
            cout << "Error: this plate number is already registered.\n";
            return;
        }
    }

    vehicles.push_back(Vehicle(nextVehicleId++, plate, model, ownerId));
    cout << "Vehicle registered successfully.\n";
}

void editVehicle(vector<Vehicle>& vehicles) {
    int id = readInt("Enter vehicle ID to edit: ");
    int index = findVehicle(vehicles, id);
    if (index == -1) {
        cout << "Vehicle not found.\n";
        return;
    }

    string plate = readText("Enter new plate number: ");
    if (plate.empty()) {
        cout << "Plate number cannot be empty.\n";
        return;
    }
    for (int i = 0; i < static_cast<int>(vehicles.size()); ++i) {
        if (i != index && vehicles[i].getPlateNumber() == plate) {
            cout << "Error: that plate number is already registered.\n";
            return;
        }
    }
    vehicles[index].setPlateNumber(plate);
    cout << "Vehicle updated successfully.\n";
}

void deleteVehicle(vector<Vehicle>& vehicles) {
    int id = readInt("Enter vehicle ID to delete: ");
    int index = findVehicle(vehicles, id);
    if (index == -1) {
        cout << "Vehicle not found.\n";
        return;
    }
    vehicles.erase(vehicles.begin() + index);
    cout << "Vehicle deleted successfully.\n";
}

void applyForPermit(vector<Permit>& permits, const vector<Vehicle>& vehicles,
                    int& nextPermitId) {
    cout << "\n--- Apply for Permit ---\n";
    if (vehicles.empty()) {
        cout << "Register a vehicle before applying for a permit.\n";
        return;
    }

    int vehicleId = readInt("Vehicle ID: ");
    if (findVehicle(vehicles, vehicleId) == -1) {
        cout << "Vehicle not found. Permit application cancelled.\n";
        return;
    }

    string type = readText("Permit type (Student/Staff/Visitor): ");
    string start = readText("Start date (YYYY-MM-DD): ");
    string end = readText("End date (YYYY-MM-DD): ");
    double fee = readDouble("Permit fee: ");

    Permit p(nextPermitId++, vehicleId, type, start, end, fee);
    if (!p.validate()) {
        cout << "Invalid permit information.\n";
        return;
    }
    permits.push_back(p);
    cout << "Permit application submitted. Current status: Pending\n";
}

void listPermits(const vector<Permit>& permits) {
    cout << "\n--- Permit Applications ---\n";
    if (permits.empty()) {
        cout << "No permit applications found.\n";
        return;
    }
    for (const Permit& p : permits) {
        cout << "Permit ID: " << p.getPermitId()
             << " | Vehicle ID: " << p.getVehicleId()
             << " | Status: " << p.getStatus() << '\n';
    }
}

void approveOrRevokePermit(vector<Permit>& permits, Administrator& admin,
                           bool approve) {
    int id = readInt("Enter permit ID: ");
    int index = findPermit(permits, id);
    if (index == -1) {
        cout << "Permit not found.\n";
        return;
    }
    if (approve) admin.approvePermit(permits[index]);
    else admin.revokePermit(permits[index]);
}

void recordViolation(vector<Violation>& violations,
                     EnforcementOfficer& officer, int& nextViolationId) {
    cout << "\n--- Record Parking Violation ---\n";
    string type = readText("Violation type: ");
    string location = readText("Location: ");
    string date = readText("Date/time: ");
    string photo = readText("Photo filename/reference (required): ");
    double fine = readDouble("Fine amount: ");

    if (type.empty() || location.empty() || date.empty() ||
        photo.empty() || fine < 0) {
        cout << "Invalid details. A photo reference and non-negative fine are required.\n";
        return;
    }

    violations.push_back(officer.recordViolation(
        nextViolationId++, type, location, date, photo, fine));
    cout << "Fine amount: " << fine << '\n';
}

void listViolations(const vector<Violation>& violations) {
    cout << "\n--- Violation Records ---\n";
    if (violations.empty()) {
        cout << "No violations recorded.\n";
        return;
    }
    for (const Violation& v : violations) {
        cout << "Violation ID: " << v.getViolationId()
             << " | Fine: " << v.assignFine() << '\n';
    }
}

void submitAppeal(vector<Appeal>& appeals, const vector<Violation>& violations,
                  int& nextAppealId) {
    cout << "\n--- Submit Fine Appeal ---\n";
    int violationId = readInt("Violation ID: ");
    bool found = false;
    for (const Violation& v : violations)
        if (v.getViolationId() == violationId) found = true;

    if (!found) {
        cout << "Violation not found. Appeal cannot be submitted.\n";
        return;
    }

    int userId = readInt("Your user ID: ");
    string reason = readText("Reason for appeal: ");
    string date = readText("Submission date (YYYY-MM-DD): ");

    Appeal appeal(nextAppealId++, violationId, reason, date);
    if (!appeal.submit(reason)) {
        cout << "Appeal reason cannot be empty.\n";
        return;
    }
    appeals.push_back(appeal);
    cout << "Appeal submitted successfully for user " << userId << ".\n";
}

void decideAppeal(vector<Appeal>& appeals) {
    if (appeals.empty()) {
        cout << "There are no appeals to review.\n";
        return;
    }
    cout << "\n--- Review Appeals ---\n";
    for (int i = 0; i < static_cast<int>(appeals.size()); ++i)
        cout << "Appeal ID: " << i + 1
             << " | Violation ID: " << "recorded"
             << " | Status: " << appeals[i].getStatus() << '\n';

    int number = readInt("Enter appeal number from the list: ");
    if (number < 1 || number > static_cast<int>(appeals.size())) {
        cout << "Invalid appeal number.\n";
        return;
    }
    int decision = readInt("Enter 1 to approve or 2 to reject: ");
    if (decision != 1 && decision != 2) {
        cout << "Invalid decision.\n";
        return;
    }
    appeals[number - 1].setDecision(decision == 1);
    cout << "Appeal decision saved: "
         << appeals[number - 1].getStatus() << '\n';
}

void showReport(const vector<Vehicle>& vehicles,
                const vector<Permit>& permits,
                const vector<Violation>& violations,
                const vector<Appeal>& appeals,
                const ParkingLot& lot) {
    cout << "\n========== PARKING SYSTEM REPORT ==========\n";
    cout << "Registered vehicles: " << vehicles.size() << '\n';
    cout << "Permit applications: " << permits.size() << '\n';
    cout << "Violation records: " << violations.size() << '\n';
    cout << "Appeals submitted: " << appeals.size() << '\n';
    lot.displayAvailability();

    double totalFines = 0;
    for (const Violation& v : violations)
        totalFines += v.assignFine();
    cout << "Total recorded fines: " << totalFines << '\n';
    cout << "===========================================\n";
}

void studentStaffMenu(vector<Vehicle>& vehicles, vector<Permit>& permits,
                      const vector<Violation>& violations,
                      vector<Appeal>& appeals, int& nextVehicleId,
                      int& nextPermitId, int& nextAppealId) {
    int choice;
    do {
        cout << "\n===== STUDENT / STAFF MENU =====\n"
             << "1. Register vehicle\n"
             << "2. View vehicles\n"
             << "3. Edit vehicle plate\n"
             << "4. Delete vehicle\n"
             << "5. Apply for permit\n"
             << "6. View permits\n"
             << "7. Submit fine appeal\n"
             << "0. Back\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: registerVehicle(vehicles, nextVehicleId); break;
            case 2: listVehicles(vehicles); break;
            case 3: editVehicle(vehicles); break;
            case 4: deleteVehicle(vehicles); break;
            case 5: applyForPermit(permits, vehicles, nextPermitId); break;
            case 6: listPermits(permits); break;
            case 7: submitAppeal(appeals, violations, nextAppealId); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void administratorMenu(vector<Vehicle>& vehicles, vector<Permit>& permits,
                       vector<Violation>& violations, vector<Appeal>& appeals,
                       Administrator& admin, ParkingLot& lot) {
    int choice;
    do {
        cout << "\n========== ADMINISTRATOR MENU ==========\n"
             << "1. View vehicles\n"
             << "2. View permit applications\n"
             << "3. Approve permit\n"
             << "4. Revoke permit\n"
             << "5. Review appeals\n"
             << "6. Generate report\n"
             << "0. Back\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: listVehicles(vehicles); break;
            case 2: listPermits(permits); break;
            case 3: approveOrRevokePermit(permits, admin, true); break;
            case 4: approveOrRevokePermit(permits, admin, false); break;
            case 5: decideAppeal(appeals); break;
            case 6: showReport(vehicles, permits, violations, appeals, lot); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

void officerMenu(vector<Violation>& violations,
                 EnforcementOfficer& officer, int& nextViolationId) {
    int choice;
    do {
        cout << "\n========== ENFORCEMENT OFFICER MENU ==========\n"
             << "1. Record violation\n"
             << "2. View violations\n"
             << "0. Back\n";
        choice = readInt("Choice: ");
        switch (choice) {
            case 1: recordViolation(violations, officer, nextViolationId); break;
            case 2: listViolations(violations); break;
            case 0: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}

int main() {
    Administrator admin(1, "Campus Administrator", "admin@campus.edu",
                        "admin", "admin123");
    EnforcementOfficer officer(2, "Campus Officer", "officer@campus.edu",
                               "officer", "officer123", "B101");
    ParkingLot lot(1, "Main Campus", 100);

    vector<Vehicle> vehicles;
    vector<Permit> permits;
    vector<Violation> violations;
    vector<Appeal> appeals;

    int nextVehicleId = 1;
    int nextPermitId = 1;
    int nextViolationId = 1;
    int nextAppealId = 1;

    int choice;
    do {
        cout << "\n==============================================\n"
             << " SMART CAMPUS PARKING & PERMIT MANAGEMENT\n"
             << "==============================================\n"
             << "1. Student / Staff portal\n"
             << "2. Administrator login\n"
             << "3. Enforcement officer login\n"
             << "4. View parking availability\n"
             << "5. Vehicle enters parking lot\n"
             << "6. Vehicle leaves parking lot\n"
             << "0. Exit\n";

        choice = readInt("Select an option: ");

        switch (choice) {
            case 1:
                studentStaffMenu(vehicles, permits, violations, appeals,
                                 nextVehicleId, nextPermitId, nextAppealId);
                break;
            case 2: {
                string username = readText("Administrator username: ");
                string password = readText("Administrator password: ");
                if (admin.login(username, password))
                    administratorMenu(vehicles, permits, violations, appeals,
                                      admin, lot);
                else
                    cout << "Login failed. Incorrect administrator credentials.\n";
                break;
            }
            case 3: {
                string username = readText("Officer username: ");
                string password = readText("Officer password: ");
                if (officer.login(username, password))
                    officerMenu(violations, officer, nextViolationId);
                else
                    cout << "Login failed. Incorrect officer credentials.\n";
                break;
            }
            case 4:
                lot.displayAvailability();
                break;
            case 5:
                lot.updateOccupancy(1);
                cout << "Vehicle entry processed.\n";
                lot.displayAvailability();
                break;
            case 6:
                lot.updateOccupancy(-1);
                cout << "Vehicle exit processed.\n";
                lot.displayAvailability();
                break;
            case 0:
                cout << "Thank you for using the Smart Campus Parking System.\n";
                break;
            default:
                cout << "Invalid choice. Please try again.\n";
        }
    } while (choice != 0);

    return 0;
}
