
#include <iostream>
#include "model.h"
#include "View.h"
#include "controller.h"
using namespace std;
int main() {

    // Create administrator
    Administrator admin(
        1, "Ahmed", "admin@gmail.com",
        "admin", "1234"
    );

    // Create enforcement officer
    EnforcementOfficer officer(
        2, "Omar", "officer@gmail.com",
        "officer", "5678", "B101"
    );

    // Create parking lot
    ParkingLot lot(1, "Main Campus", 100);

    // Create View and Controller
    ParkingView view;

    ParkingController controller(
        admin, officer, lot
    );

    // Demonstrate polymorphism
    User* user = &admin;
    view.showRole(user->getRole());

    // Register vehicle
    Vehicle v1(1, "ABC123", "Toyota", 10);
    controller.addVehicle(v1);

    // Apply for permit
    Permit p1(
        1, 1, "Student",
        "2026-12-01", "2027-06-01", 500
    );

    controller.applyForPermit(p1);

    // Approve permit
    controller.approvePermit(1);

    // Display permit
    controller.showPermit(1, view);

    // Display parking availability
    controller.showParkingAvailability(view);

    // Update occupancy
    controller.updateOccupancy(1);

    controller.showParkingAvailability(view);

    // Record violation
    controller.recordViolation(
        1, "Wrong Parking", "Lot A",
        "2026-12-19", "photo.jpg", 200
    );

    // Submit appeal
    controller.submitAppeal(
        1, 1, "Incorrect violation",
        "2026-12-19"
    );

    return 0;
}
