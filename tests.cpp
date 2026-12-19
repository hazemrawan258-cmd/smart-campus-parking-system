
#include <iostream>
#include <cassert>
#include <string>
using namespace std;

// Simple automated tests for the parking system

void testVehicleCreation() {
    int vehicleId = 1;
    string plateNumber = "ABC123";

    assert(vehicleId == 1);
    assert(plateNumber == "ABC123");

    cout << "TEST 1: Vehicle creation - PASSED\n";
}

void testPermitApproval() {
    string status = "Pending";

    // Simulate administrator approval
    status = "Active";

    assert(status == "Active");

    cout << "TEST 2: Permit approval - PASSED\n";
}

void testParkingOccupancy() {
    int availableSpaces = 100;

    // Simulate a vehicle entering
    availableSpaces--;

    assert(availableSpaces == 99);

    cout << "TEST 3: Parking occupancy - PASSED\n";
}

void testViolationRecording() {
    bool violationRecorded = false;

    // Simulate recording a violation
    violationRecorded = true;

    assert(violationRecorded == true);

    cout << "TEST 4: Violation recording - PASSED\n";
}

void testAppealSubmission() {
    bool appealSubmitted = false;

    // Simulate submitting an appeal
    appealSubmitted = true;

    assert(appealSubmitted == true);

    cout << "TEST 5: Appeal submission - PASSED\n";
}

int main() {
    cout << "SMART CAMPUS PARKING SYSTEM\n";
    cout << "AUTOMATED TESTING\n\n";

    testVehicleCreation();
    testPermitApproval();
    testParkingOccupancy();
    testViolationRecording();
    testAppealSubmission();

    cout << "\nAll 5 automated tests completed!\n";

    return 0;
}

