#ifndef ACCESS_PASS_H
#define ACCESS_PASS_H

#include <string>
using namespace std;

// Base Pass (Abstract)
class AccessPass {
protected:
    string passId;
    string qrCode;
    string validFrom;
    string validUntil;
    string status;

public:
    AccessPass(string id, string from, string until, string st = "PendingPayment")
        : passId(id), validFrom(from), validUntil(until), status(st) {}

    virtual ~AccessPass() {}

    virtual string getPassType() const = 0;
    virtual string getPlate() const = 0;
    virtual double calculateFee() const = 0;
    virtual bool canAccessFacultyZone() const = 0;

    string generateQR() {
        qrCode = "SCPMS-QR[" + passId + "|" + getPlate() + "|" + validUntil + "]";
        return qrCode;
    }

    bool isValidAt(string currentDate) const {
        return status == "Active" && currentDate >= validFrom && currentDate <= validUntil;
    }

    void activate() {
        status = "Active";
        generateQR();
    }

    void deactivate() { status = "Deactivated"; }

    string getPassId() const { return passId; }
    string getQrCode() const { return qrCode; }
    string getValidFrom() const { return validFrom; }
    string getValidUntil() const { return validUntil; }
    string getStatus() const { return status; }
};

class ParkingPermit : public AccessPass {
private:
    string vehicleId;
    string plateNumber;
    string permitTier; // Semester / Annual
    bool facultyZoneAccess;

public:
    ParkingPermit(string id, string vehId, string plate, string tier,
                  bool facultyAccess, string from, string until, string st = "PendingPayment")
        : AccessPass(id, from, until, st), vehicleId(vehId), plateNumber(plate),
          permitTier(tier), facultyZoneAccess(facultyAccess) {
        generateQR();
    }

    string getPassType() const override { return "ParkingPermit"; }
    string getPlate() const override { return plateNumber; }
    double calculateFee() const override {
        return (permitTier == "Annual") ? 900.0 : 500.0;
    }
    bool canAccessFacultyZone() const override { return facultyZoneAccess; }

    bool renewPermit(string newExpiry) {
        if (newExpiry <= validUntil) return false;
        validUntil = newExpiry;
        activate();
        return true;
    }

    string getVehicleId() const { return vehicleId; }
    string getPermitTier() const { return permitTier; }
};

class VisitorPass : public AccessPass {
private:
    string temporaryPlate;
    bool isHostSponsored;
    string hostId;

public:
    VisitorPass(string id, string tempPlate, bool sponsored,
                string from, string until, string st = "PendingPayment", string sponsor = "")
        : AccessPass(id, from, until, st), temporaryPlate(tempPlate),
          isHostSponsored(sponsored), hostId(sponsor) {
        generateQR();
    }

    string getPassType() const override { return "VisitorPass"; }
    string getPlate() const override { return temporaryPlate; }
    double calculateFee() const override {
        return isHostSponsored ? 0.0 : 50.0;
    }
    bool canAccessFacultyZone() const override { return false; }

    void approveByHost(string staffId) {
        hostId = staffId;
        isHostSponsored = true;
        activate();
    }

    bool getIsHostSponsored() const { return isHostSponsored; }
    string getHostId() const { return hostId; }
};

#endif
