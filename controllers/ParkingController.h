#ifndef PARKING_CONTROLLER_H
#define PARKING_CONTROLLER_H

#include <vector>
#include <string>
#include "../models/User.h"
#include "../models/Vehicle.h"
#include "../models/AccessPass.h"
#include "../models/ParkingZone.h"
#include "../models/Gate.h"
#include "../models/Citation.h"
#include "../models/PaymentTransaction.h"
#include "../storage/CsvStorage.h"
using namespace std;

class ParkingController {
private:
    IDataStore* dataStore;
    IPaymentGateway* paymentGateway;

    vector<User*> users;
    vector<AccessPass*> passes; // Polymorphic passes
    vector<ParkingZone> zones;
    vector<Gate> gates;
    vector<Vehicle> vehicles;
    vector<Citation> citations;
    vector<Appeal> appeals;
    vector<PaymentTransaction> transactions;
    vector<GateLog> gateLogs;
    vector<string> notifications;

    double defaultFineRate;

    string makeId(string prefix, int count) {
        return prefix + "-" + to_string(100 + count + 1);
    }

    void notify(string to, string msg) {
        notifications.push_back("[Notification -> " + to + "] " + msg);
    }

public:
    // Dependency Injection
    ParkingController(IDataStore* store, IPaymentGateway* gateway)
        : dataStore(store), paymentGateway(gateway), defaultFineRate(200.0) {
        loadOrSeedData();
    }

    ~ParkingController() {
        for (int i = 0; i < (int)users.size(); i++) delete users[i];
        for (int i = 0; i < (int)passes.size(); i++) delete passes[i];
    }

    void loadOrSeedData() {
        users.push_back(new UniversityMember("U1", "Youssef Saber", "youssef@cu.edu.eg", "01000000001", "SSO-20255084", "Student", "CS-AI", true));
        users.push_back(new UniversityMember("U2", "Dr. Ahmed Staff", "ahmed@cu.edu.eg", "01000000002", "SSO-STAFF01", "Staff", "CS", true));
        users.push_back(new UniversityMember("U3", "Graduated Student", "grad@cu.edu.eg", "01000000003", "SSO-INACTIVE", "Student", "CS", false));
        users.push_back(new Visitor("V1", "External Guest", "guest@mail.com", "01111111111", "TOKEN-GUEST-123", "2026-12-31"));
        users.push_back(new EnforcementOfficer("O1", "Officer Karim", "karim@cu.edu.eg", "01222222222", "BADGE-09", "Z-A"));
        users.push_back(new ParkingAdministrator("A1", "Admin Doaa", "admin@cu.edu.eg", "01555555555", "SuperAdmin"));
        users.push_back(new SecuritySupervisor("SUP1", "Supervisor Tarek", "tarek@cu.edu.eg", "01099999999", "Morning"));

        zones = dataStore->loadZones();
        vehicles = dataStore->loadVehicles();
        citations = dataStore->loadCitations();

        if (zones.empty()) {
            zones.push_back(ParkingZone("Z-A", "Main Student Zone A", 200, 50, false));
            zones.push_back(ParkingZone("Z-B", "Faculty Zone B", 300, 20, true));
            zones.push_back(ParkingZone("Z-V", "Visitor Parking Zone", 50, 10, false));
        }

        gates.push_back(Gate("G-1", "Z-A", "Main Gate North", "Entry", true, 85.0));
        gates.push_back(Gate("G-2", "Z-B", "Faculty Gate East", "Entry", true, 85.0));
        gates.push_back(Gate("G-3", "Z-V", "Visitor Gate South", "Entry", true, 85.0));
    }

    void saveData() {
        dataStore->saveZones(zones);
        dataStore->saveVehicles(vehicles);
        dataStore->saveCitations(citations);
    }

    // FR01: Auth
    User* loginViaSSO(string ssoId) {
        for (int i = 0; i < (int)users.size(); i++) {
            UniversityMember* m = dynamic_cast<UniversityMember*>(users[i]);
            if (m != nullptr && m->getSsoId() == ssoId) {
                return m->isActiveMember() ? m : nullptr;
            }
            if (users[i]->getUserId() == ssoId && users[i]->getRole() != "Visitor") {
                return users[i];
            }
        }
        return nullptr;
    }

    Visitor* loginVisitorViaToken(string token, string currentDate) {
        for (int i = 0; i < (int)users.size(); i++) {
            Visitor* v = dynamic_cast<Visitor*>(users[i]);
            if (v != nullptr && v->getOneTimeToken() == token && v->isTokenValid(currentDate)) {
                v->markTokenUsed();
                return v;
            }
        }
        return nullptr;
    }

    // FR02: Vehicles & Permits
    string registerVehicle(string ownerId, string plate, string type) {
        string vId = makeId("VEH", (int)vehicles.size());
        vehicles.push_back(Vehicle(vId, ownerId, plate, type, "Pending"));
        saveData();
        return vId;
    }

    bool approveVehicle(string vehicleId, bool approve) {
        for (int i = 0; i < (int)vehicles.size(); i++) {
            if (vehicles[i].getVehicleId() == vehicleId) {
                vehicles[i].updateApprovalStatus(approve ? "Approved" : "Rejected");
                notify(vehicles[i].getOwnerId(), "Vehicle " + vehicles[i].getPlateNumber() + " " + vehicles[i].getApprovalStatus());
                saveData();
                return true;
            }
        }
        return false;
    }

    ParkingPermit* applyForPermit(UniversityMember* member, string vehicleId,
                                  string tier, string fromDate, string untilDate) {
        if (member == nullptr || !member->isActiveMember()) return nullptr;

        string plate = "";
        for (int i = 0; i < (int)vehicles.size(); i++) {
            if (vehicles[i].getVehicleId() == vehicleId &&
                vehicles[i].getOwnerId() == member->getUserId() &&
                vehicles[i].getApprovalStatus() == "Approved") {
                plate = vehicles[i].getPlateNumber();
                break;
            }
        }
        if (plate.empty()) return nullptr;

        string pId = makeId("PRM", (int)passes.size());
        bool facultyAccess = (member->getRole() == "Staff");
        ParkingPermit* permit = new ParkingPermit(pId, vehicleId, plate, tier, facultyAccess, fromDate, untilDate);

        double fee = permit->calculateFee();
        PaymentTransaction tx(makeId("TXN", (int)transactions.size()), pId, fee, "Permit", "Pending", fromDate);
        if (!paymentGateway->pay(member->getUserId(), fee) || !tx.processPayment()) {
            delete permit;
            return nullptr;
        }

        permit->activate();
        passes.push_back(permit);
        transactions.push_back(tx);
        notify(member->getEmail(), "Permit Active! QR: " + permit->getQrCode());
        return permit;
    }

    // FR03: Visitor Passes
    VisitorPass* preRegisterVisitorByHost(UniversityMember* staff, string visitorEmail,
                                          string tempPlate, string fromDate, string untilDate) {
        if (staff == nullptr || !staff->canSponsorVisitor()) return nullptr;
        ParkingZone* vZone = findZone("Z-V");
        if (vZone != nullptr && vZone->getAvailableSpaces() <= 0) return nullptr;

        string pId = makeId("VP", (int)passes.size());
        VisitorPass* vp = new VisitorPass(pId, Vehicle::normalizePlate(tempPlate), true, fromDate, untilDate);
        vp->approveByHost(staff->getUserId());
        passes.push_back(vp);
        notify(visitorEmail, "Host Visitor Pass Ready! QR: " + vp->getQrCode());
        return vp;
    }

    VisitorPass* selfRegisterVisitorPass(Visitor* visitor, string tempPlate,
                                         string fromDate, string untilDate) {
        if (visitor == nullptr) return nullptr;
        ParkingZone* vZone = findZone("Z-V");
        if (vZone != nullptr && vZone->getAvailableSpaces() <= 0) return nullptr;

        string pId = makeId("VP", (int)passes.size());
        VisitorPass* vp = new VisitorPass(pId, Vehicle::normalizePlate(tempPlate), false, fromDate, untilDate);

        double fee = vp->calculateFee();
        PaymentTransaction tx(makeId("TXN", (int)transactions.size()), pId, fee, "VisitorPass", "Pending", fromDate);
        if (!paymentGateway->pay(visitor->getUserId(), fee) || !tx.processPayment()) {
            delete vp;
            return nullptr;
        }

        vp->activate();
        passes.push_back(vp);
        transactions.push_back(tx);
        notify(visitor->getEmail(), "Visitor Pass Active! QR: " + vp->getQrCode());
        return vp;
    }

    // FR04-FR06: Gates & Occupancy
    ParkingZone* findZone(string zoneId) {
        for (int i = 0; i < (int)zones.size(); i++) {
            if (zones[i].getZoneId() == zoneId) return &zones[i];
        }
        return nullptr;
    }

    GateLog processGateEntryANPR(string gateId, string rawPlate, double confidence, string currentDate) {
        string plate = Vehicle::normalizePlate(rawPlate);
        Gate* gate = nullptr;
        for (int i = 0; i < (int)gates.size(); i++) {
            if (gates[i].getGateId() == gateId) { gate = &gates[i]; break; }
        }

        string logId = makeId("LOG", (int)gateLogs.size());
        if (gate == nullptr) return GateLog(logId, gateId, currentDate, plate, confidence, "Denied", false);

        // Low confidence -> Guard
        if (!gate->verifyPlate(plate, confidence)) {
            GateLog lowLog(logId, gateId, currentDate, plate, confidence, "PendingGuardReview", true);
            gateLogs.push_back(lowLog);
            return lowLog;
        }

        ParkingZone* zone = findZone(gate->getZoneId());
        bool authorized = false;

        for (int i = 0; i < (int)passes.size(); i++) {
            if (passes[i]->isValidAt(currentDate) && passes[i]->getPlate() == plate) {
                if (zone != nullptr && zone->getIsFacultyOnly() && !passes[i]->canAccessFacultyZone()) {
                    authorized = false;
                } else {
                    authorized = true;
                }
                break;
            }
        }

        if (authorized && zone != nullptr && zone->getAvailableSpaces() > 0) {
            zone->recordEntry();
            saveData();
            GateLog okLog(logId, gateId, currentDate, plate, confidence, "Authorized", false);
            gateLogs.push_back(okLog);
            return okLog;
        }

        GateLog denied(logId, gateId, currentDate, plate, confidence, "Denied", false);
        gateLogs.push_back(denied);
        return denied;
    }

    bool processGateExit(string zoneId) {
        ParkingZone* zone = findZone(zoneId);
        if (zone == nullptr || zone->getCurrentOccupancy() <= 0) return false;
        zone->recordExit();
        saveData();
        return true;
    }

    bool resolveManualGateReview(string logId, bool approve) {
        for (int i = 0; i < (int)gateLogs.size(); i++) {
            if (gateLogs[i].getLogId() == logId && gateLogs[i].isFlagged()) {
                gateLogs[i].resolve(approve ? "Authorized" : "Denied");
                if (approve) {
                    for (int g = 0; g < (int)gates.size(); g++) {
                        if (gates[g].getGateId() == gateLogs[i].getGateId()) {
                            ParkingZone* z = findZone(gates[g].getZoneId());
                            if (z != nullptr) z->recordEntry();
                            saveData();
                            break;
                        }
                    }
                }
                return true;
            }
        }
        return false;
    }

    // FR07-FR10: Citations & Appeals
    string issueCitation(string rawPlate, string zoneId, string violationType, string date) {
        string plate = Vehicle::normalizePlate(rawPlate);
        string cId = makeId("CIT", (int)citations.size());
        citations.push_back(Citation(cId, date, plate, violationType, defaultFineRate, "Unpaid", zoneId));
        notify(plate, "Citation " + cId + " issued. Fine: " + to_string((int)defaultFineRate) + " EGP");
        saveData();
        return cId;
    }

    string submitAppeal(string citationId, string date, string reason) {
        for (int i = 0; i < (int)appeals.size(); i++) {
            if (appeals[i].getCitationId() == citationId) return ""; // No duplicates
        }
        for (int i = 0; i < (int)citations.size(); i++) {
            if (citations[i].getCitationId() == citationId && citations[i].canAppeal(date)) {
                string aId = makeId("APP", (int)appeals.size());
                appeals.push_back(Appeal(aId, citationId, date, reason));
                citations[i].setStatus("UnderAppeal");
                saveData();
                return aId;
            }
        }
        return "";
    }

    bool reviewAppeal(string appealId, string decision, double newFine, string justification) {
        if (justification.empty()) return false;
        for (int i = 0; i < (int)appeals.size(); i++) {
            if (appeals[i].getAppealId() == appealId && appeals[i].isPending()) {
                appeals[i].recordDecision(decision, justification);
                for (int c = 0; c < (int)citations.size(); c++) {
                    if (citations[c].getCitationId() == appeals[i].getCitationId()) {
                        if (decision == "Waive") citations[c].adjustFine(0.0);
                        else if (decision == "Reduce") { citations[c].adjustFine(newFine); citations[c].setStatus("Unpaid"); }
                        else citations[c].setStatus("Unpaid");
                        notify(citations[c].getCitedPlate(), "Appeal " + appealId + " -> " + decision);
                        break;
                    }
                }
                saveData();
                return true;
            }
        }
        return false;
    }

    bool payFine(string citationId, string userId, string date) {
        for (int i = 0; i < (int)citations.size(); i++) {
            if (citations[i].getCitationId() == citationId && citations[i].getStatus() == "Unpaid") {
                PaymentTransaction tx(makeId("TXN", (int)transactions.size()), citationId,
                                      citations[i].getFineAmount(), "Fine", "Pending", date);
                if (paymentGateway->pay(userId, citations[i].getFineAmount()) && tx.processPayment()) {
                    citations[i].markAsPaid();
                    transactions.push_back(tx);
                    saveData();
                    return true;
                }
            }
        }
        return false;
    }

    // FR11: Capacity
    bool configureZoneCapacity(string zoneId, int newCapacity) {
        ParkingZone* z = findZone(zoneId);
        if (z != nullptr && z->setTotalCapacity(newCapacity)) {
            saveData();
            return true;
        }
        return false;
    }

    const vector<ParkingZone>& getZones() const { return zones; }
    const vector<Vehicle>& getVehicles() const { return vehicles; }
    const vector<Citation>& getCitations() const { return citations; }
    const vector<Appeal>& getAppeals() const { return appeals; }
    const vector<GateLog>& getGateLogs() const { return gateLogs; }
    const vector<PaymentTransaction>& getTransactions() const { return transactions; }
    const vector<string>& getNotifications() const { return notifications; }
};

#endif
