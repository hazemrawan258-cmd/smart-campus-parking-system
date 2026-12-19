
#ifndef MODEL_H
#define MODEL_H

#include <iostream>
#include <string>

using namespace std;


// 1. VEHICLE CLASS
class Vehicle {
private:
    int vehicleId;
    string plateNumber;
    string model;
    int ownerId;

public:
    Vehicle(int id, string plate, string m, int owner) {
        vehicleId = id;
        plateNumber = plate;
        model = m;
        ownerId = owner;
    }

    int getVehicleId() const {
        return vehicleId;
    }

    string getPlateNumber() const {
        return plateNumber;
    }

    string getModel() const {
        return model;
    }

    void setPlateNumber(string plate) {
        plateNumber = plate;
    }

    bool validate() const {
        return !plateNumber.empty();
    }

    void display() const {
        cout << "Plate: " << plateNumber << endl;
        cout << "Model: " << model << endl;
    }
};


// 2. PERMIT CLASS
class Permit {
private:
    int permitId;
    int vehicleId;
    string type;
    string startDate;
    string endDate;
    string status;
    double fee;

public:
    Permit(int id, int vehicle, string t,
           string start, string end, double f) {

        permitId = id;
        vehicleId = vehicle;
        type = t;
        startDate = start;
        endDate = end;
        fee = f;
        status = "Pending";
    }

    int getPermitId() const {
        return permitId;
    }

    int getVehicleId() const {
        return vehicleId;
    }

    string getStatus() const {
        return status;
    }

    void activate() {
        status = "Active";
    }

    void revoke() {
        status = "Revoked";
    }

    bool isValid() const {
        return status == "Active";
    }

    bool validate() const {
        return fee >= 0 && !type.empty();
    }
};


// 3. VIOLATION CLASS
class Violation {
private:
    int violationId;
    string type;
    string location;
    string dateTime;
    string photo;
    double fineAmount;

public:
    Violation(int id, string t, string loc,
              string date, string p, double fine) {

        violationId = id;
        type = t;
        location = loc;
        dateTime = date;
        photo = p;
        fineAmount = fine;
    }

    int getViolationId() const {
        return violationId;
    }

    double assignFine() const {
        return fineAmount;
    }

    void notifyUser() const {
        cout << "User notified about violation "
             << violationId << endl;
    }
};


// 4. PARKING LOT CLASS
class ParkingLot {
private:
    int lotId;
    string name;
    int capacity;
    int occupied;

public:
    ParkingLot(int id, string n, int cap) {
        lotId = id;
        name = n;
        capacity = cap;
        occupied = 0;
    }

    int getAvailableSpaces() const {
        return capacity - occupied;
    }

    void updateOccupancy(int change) {
        if (occupied + change >= 0 &&
            occupied + change <= capacity) {
            occupied += change;
        }
    }

    void displayAvailability() const {
        cout << "Parking Lot: " << name << endl;
        cout << "Available spaces: "
             << getAvailableSpaces() << endl;
    }
};


// 5. APPEAL CLASS
class Appeal {
private:
    int appealId;
    int violationId;
    string reason;
    string submissionDate;
    string status;

public:
    Appeal(int id, int violation, string r,
           string date) {

        appealId = id;
        violationId = violation;
        reason = r;
        submissionDate = date;
        status = "Pending";
    }

    bool submit(string r) {
        if (r.empty())
            return false;

        reason = r;
        status = "Pending";
        return true;
    }

    void setDecision(bool approved) {
        if (approved)
            status = "Approved";
        else
            status = "Rejected";
    }

    string getStatus() const {
        return status;
    }
};


// 6. USER CLASS (ABSTRACT PARENT)
class User {
protected:
    int userId;
    string fullName;
    string email;
    string username;
    string password;

public:
    User(int id, string name, string e,
         string u, string p) {

        userId = id;
        fullName = name;
        email = e;
        username = u;
        password = p;
    }

    int getUserId() const {
        return userId;
    }

    string getFullName() const {
        return fullName;
    }

    void setEmail(string e) {
        email = e;
    }

    bool registerUser() const {
        return !username.empty() &&
               !password.empty() &&
               !email.empty();
    }

    bool login(string u, string p) const {
        return username == u && password == p;
    }

    virtual string getRole() const = 0;

    virtual ~User() {}
};


// 7. ADMINISTRATOR CLASS
class Administrator : public User {
public:
    Administrator(int id, string name,
                  string email, string username,
                  string password)
        : User(id, name, email, username, password) {
    }

    string getRole() const override {
        return "Administrator";
    }

    void approvePermit(Permit& p) {
        p.activate();
        cout << "Permit approved!" << endl;
    }

    void revokePermit(Permit& p) {
        p.revoke();
        cout << "Permit revoked!" << endl;
    }

    void generateReport() const {
        cout << "Parking report generated." << endl;
    }
};


// 8. ENFORCEMENT OFFICER CLASS
class EnforcementOfficer : public User {
private:
    string badgeNumber;

public:
    EnforcementOfficer(int id, string name,
                       string email, string username,
                       string password, string badge)
        : User(id, name, email, username, password) {

        badgeNumber = badge;
    }

    string getRole() const override {
        return "Enforcement Officer";
    }

    bool verifyPermit(const Permit& p) const {
        return p.isValid();
    }

    Violation recordViolation(
        int id, string type, string location,
        string date, string photo, double fine) {

        cout << "Violation recorded!" << endl;

        return Violation(id, type, location,
                         date, photo, fine);
    }
};

#endif
