
#ifndef VIEW_H
#define VIEW_H

#include "model.h"
#include <iostream>
#include <string>

using namespace std;

class ParkingView {
public:

    void showMessage(string message) {
        cout << message << endl;
    }

    void showPermitStatus(const Permit& p) {
        cout << "Permit ID: "
             << p.getPermitId() << endl;

        cout << "Status: "
             << p.getStatus() << endl;
    }

    void showParkingLot(const ParkingLot& lot) {
        lot.displayAvailability();
    }

    void showRole(string role) {
        cout << "User role: " << role << endl;
    }
};

#endif

