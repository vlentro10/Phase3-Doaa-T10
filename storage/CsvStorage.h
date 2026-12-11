#ifndef CSV_STORAGE_H
#define CSV_STORAGE_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include "../models/ParkingZone.h"
#include "../models/Vehicle.h"
#include "../models/Citation.h"
using namespace std;

// Storage interface (DIP)
class IDataStore {
public:
    virtual ~IDataStore() {}
    virtual void saveZones(const vector<ParkingZone>& zones) = 0;
    virtual vector<ParkingZone> loadZones() = 0;
    virtual void saveVehicles(const vector<Vehicle>& vehicles) = 0;
    virtual vector<Vehicle> loadVehicles() = 0;
    virtual void saveCitations(const vector<Citation>& citations) = 0;
    virtual vector<Citation> loadCitations() = 0;
};

// Payment interface (DIP)
class IPaymentGateway {
public:
    virtual ~IPaymentGateway() {}
    virtual bool pay(string userId, double amount) = 0;
    virtual bool refund(string transactionId, double amount) = 0;
};

// Simulated gateway (no local cards)
class SimplePaymentGateway : public IPaymentGateway {
public:
    bool pay(string userId, double amount) override {
        return !userId.empty() && amount >= 0.0;
    }
    bool refund(string transactionId, double amount) override {
        return !transactionId.empty() && amount > 0.0;
    }
};

// CSV persistence
class CsvStorage : public IDataStore {
private:
    string prefix;

    vector<string> splitLine(string line) {
        vector<string> parts;
        stringstream ss(line);
        string item;
        while (getline(ss, item, ',')) {
            parts.push_back(item);
        }
        return parts;
    }

public:
    CsvStorage(string filePrefix = "scpms_") : prefix(filePrefix) {}

    void saveZones(const vector<ParkingZone>& zones) override {
        ofstream out(prefix + "zones.csv");
        out << "zoneId,zoneName,totalCapacity,currentOccupancy,isFacultyOnly\n";
        for (int i = 0; i < (int)zones.size(); i++) {
            out << zones[i].getZoneId() << "," << zones[i].getZoneName() << ","
                << zones[i].getTotalCapacity() << "," << zones[i].getCurrentOccupancy() << ","
                << (zones[i].getIsFacultyOnly() ? 1 : 0) << "\n";
        }
    }

    vector<ParkingZone> loadZones() override {
        vector<ParkingZone> list;
        ifstream in(prefix + "zones.csv");
        string line;
        if (!in.is_open()) return list;
        getline(in, line);
        while (getline(in, line)) {
            vector<string> p = splitLine(line);
            if (p.size() >= 5) {
                list.push_back(ParkingZone(p[0], p[1], stoi(p[2]), stoi(p[3]), p[4] == "1"));
            }
        }
        return list;
    }

    void saveVehicles(const vector<Vehicle>& vehicles) override {
        ofstream out(prefix + "vehicles.csv");
        out << "vehicleId,ownerId,plateNumber,vehicleType,approvalStatus\n";
        for (int i = 0; i < (int)vehicles.size(); i++) {
            out << vehicles[i].getVehicleId() << "," << vehicles[i].getOwnerId() << ","
                << vehicles[i].getPlateNumber() << "," << vehicles[i].getVehicleType() << ","
                << vehicles[i].getApprovalStatus() << "\n";
        }
    }

    vector<Vehicle> loadVehicles() override {
        vector<Vehicle> list;
        ifstream in(prefix + "vehicles.csv");
        string line;
        if (!in.is_open()) return list;
        getline(in, line);
        while (getline(in, line)) {
            vector<string> p = splitLine(line);
            if (p.size() >= 5) {
                list.push_back(Vehicle(p[0], p[1], p[2], p[3], p[4]));
            }
        }
        return list;
    }

    void saveCitations(const vector<Citation>& citations) override {
        ofstream out(prefix + "citations.csv");
        out << "citationId,issuedAt,citedPlate,violationType,fineAmount,status,zoneId\n";
        for (int i = 0; i < (int)citations.size(); i++) {
            out << citations[i].getCitationId() << "," << citations[i].getIssuedAt() << ","
                << citations[i].getCitedPlate() << "," << citations[i].getViolationType() << ","
                << citations[i].getFineAmount() << "," << citations[i].getStatus() << ","
                << citations[i].getZoneId() << "\n";
        }
    }

    vector<Citation> loadCitations() override {
        vector<Citation> list;
        ifstream in(prefix + "citations.csv");
        string line;
        if (!in.is_open()) return list;
        getline(in, line);
        while (getline(in, line)) {
            vector<string> p = splitLine(line);
            if (p.size() >= 7) {
                list.push_back(Citation(p[0], p[1], p[2], p[3], stod(p[4]), p[5], p[6]));
            }
        }
        return list;
    }
};

#endif
