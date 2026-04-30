#include <iostream>
#include <vector>
using namespace std;

// ---------------- Parking Slot ----------------
class ParkingSlot {
public:
    string slotId;
    bool isAvailable;

    ParkingSlot(string id) {
        slotId = id;
        isAvailable = true;
    }
};

// ---------------- Reservation ----------------
class Reservation {
public:
    string vehicleNo;
    string slotId;
    int duration;
    bool active;

    Reservation(string v, string s, int d) {
        vehicleNo = v;
        slotId = s;
        duration = d;
        active = true;
    }
};

// ---------------- Parking System ----------------
class ParkingSystem {
private:
    vector<ParkingSlot> slots;
    vector<Reservation> reservations;

public:
    ParkingSystem() {
        // Predefined slots
        slots.push_back(ParkingSlot("A1"));
        slots.push_back(ParkingSlot("A2"));
        slots.push_back(ParkingSlot("A3"));
        slots.push_back(ParkingSlot("B1"));
        slots.push_back(ParkingSlot("B2"));
        slots.push_back(ParkingSlot("C1"));
        slots.push_back(ParkingSlot("C2"));
    }

    // Find slot
    ParkingSlot* findSlot(string id) {
        for (auto &s : slots) {
            if (s.slotId == id)
                return &s;
        }
        return NULL;
    }

    // Reserve Slot
    void reserveSlot(string vehicleNo, string slotId, int duration) {
        ParkingSlot* slot = findSlot(slotId);

        if (!slot) {
            cout << "Invalid Slot\n";
            return;
        }

        if (duration <= 0) {
            cout << "Invalid Duration\n";
            return;
        }

        if (!slot->isAvailable) {
            cout << "Slot Not Available\n";
            return;
        }

        slot->isAvailable = false;
        reservations.push_back(Reservation(vehicleNo, slotId, duration));

        cout << "Slot Reserved Successfully\n";
    }

    // Entry
    void vehicleEntry(string vehicleNo) {
        cout << "Vehicle Entered Successfully\n";
    }

    // Exit + Fee
    void vehicleExit(string vehicleNo) {
        for (auto &r : reservations) {
            if (r.vehicleNo == vehicleNo && r.active) {
                int fee = r.duration * 10; // simple fee logic
                r.active = false;
                cout << "Exit Recorded. Fee = " << fee << endl;
                return;
            }
        }
        cout << "No active reservation found\n";
    }

    // Payment
    void processPayment(bool success) {
        if (success)
            cout << "Payment Successful\n";
        else
            cout << "Payment Failed\n";
    }

    // Report
    void generateReport() {
        cout << "Report Updated Successfully\n";
    }
};

// ---------------- Main ----------------
int main() {
    ParkingSystem system;

    int choice;
    string vehicleNo, slotId;
    int duration;
    int paymentChoice;

    do {
        cout << "\n--- Smart Parking System ---\n";
        cout << "1. Reserve Slot\n";
        cout << "2. Vehicle Entry\n";
        cout << "3. Vehicle Exit\n";
        cout << "4. Payment\n";
        cout << "5. Generate Report\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Vehicle No: ";
            cin >> vehicleNo;
            cout << "Enter Slot ID: ";
            cin >> slotId;
            cout << "Enter Duration: ";
            cin >> duration;
            system.reserveSlot(vehicleNo, slotId, duration);
            break;

        case 2:
            cout << "Enter Vehicle No: ";
            cin >> vehicleNo;
            system.vehicleEntry(vehicleNo);
            break;

        case 3:
            cout << "Enter Vehicle No: ";
            cin >> vehicleNo;
            system.vehicleExit(vehicleNo);
            break;

        case 4:
            cout << "Enter Payment Status (1=Success, 0=Fail): ";
            cin >> paymentChoice;
            system.processPayment(paymentChoice);
            break;

        case 5:
            system.generateReport();
            break;

        case 6:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 6);

    return 0;
}