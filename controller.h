#include <fstream>
#include <sstream>
#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "model.h"
#include "View.h"
#include <vector>

using namespace std;

class ParkingController {
private:
    Administrator admin;
    EnforcementOfficer officer;

    vector<Vehicle> vehicles;
    vector<Permit> permits;
    vector<Violation> violations;
    vector<Appeal> appeals;

    ParkingLot lot;

public:

    ParkingController(Administrator a,
                      EnforcementOfficer o,
                      ParkingLot l)
        : admin(a), officer(o), lot(l) {
    }

    void addVehicle(Vehicle v) {
        vehicles.push_back(v);
    }

    void applyForPermit(Permit p) {
        permits.push_back(p);
    }



void approvePermit(int id) {

    void approvePermit(int id) {
        for (int i = 0; i < (int)permits.size(); i++) {
            if (permits[i].getPermitId() == id) {
                admin.approvePermit(permits[i]);
                return;
            }
        }
    }

    void revokePermit(int id) {
        for (int i = 0; i < (int)permits.size(); i++) {
            if (permits[i].getPermitId() == id) {
                admin.revokePermit(permits[i]);
                return;
            }
        }
    }

    void showPermit(int id, ParkingView& view) {
        for (int i = 0; i < (int)permits.size(); i++) {
            if (permits[i].getPermitId() == id) {
                view.showPermitStatus(permits[i]);
                return;
            }
        }

        view.showMessage("Permit not found.");
    }

    void showParkingAvailability(ParkingView& view) {
        view.showParkingLot(lot);
    }

    void updateOccupancy(int change) {
        lot.updateOccupancy(change);
    }

    void recordViolation(int id, string type,
                         string location, string date,
                         string photo, double fine) {

        violations.push_back(
            officer.recordViolation(
                id, type, location, date, photo, fine
            )
        );
    }

    void submitAppeal(int id, int violationId,
                      string reason, string date) {

        Appeal a(id, violationId, reason, date);

        if (a.submit(reason)) {
            appeals.push_back(a);
            cout << "Appeal submitted!" << endl;
        }
        else {
            cout << "Invalid appeal reason." << endl;
        }
    }
};

#endif

