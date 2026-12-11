#ifndef VEHICLE_H
#define VEHICLE_H

#include <string>
#include <cctype>
using namespace std;

class Vehicle {
private:
    string vehicleId;
    string ownerId;
    string plateNumber;
    string vehicleType;    // Car / Motorcycle
    string approvalStatus; // Pending / Approved / Rejected

public:
    Vehicle() {}
    Vehicle(string id, string owner, string plate, string type, string status = "Pending")
        : vehicleId(id), ownerId(owner), plateNumber(normalizePlate(plate)),
          vehicleType(type), approvalStatus(status) {}

    // Normalize plate (A8)
    static string normalizePlate(string raw) {
        string clean = "";
        for (int i = 0; i < (int)raw.size(); i++) {
            if (isalnum(raw[i])) {
                clean += (char)toupper(raw[i]);
            }
        }
        return clean;
    }

    void updateApprovalStatus(string newStatus) { approvalStatus = newStatus; }

    string getVehicleId() const { return vehicleId; }
    string getOwnerId() const { return ownerId; }
    string getPlateNumber() const { return plateNumber; }
    string getVehicleType() const { return vehicleType; }
    string getApprovalStatus() const { return approvalStatus; }
};

#endif
