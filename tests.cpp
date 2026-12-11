#include <iostream>
#include <cassert>
#include <cstdio>
#include "storage/CsvStorage.h"
#include "controllers/ParkingController.h"
using namespace std;

void clearTestFiles() {
    remove("test_zones.csv");
    remove("test_vehicles.csv");
    remove("test_citations.csv");
}

// AT-01 to AT-03 (FR01)
void testAuthentication() {
    clearTestFiles();
    CsvStorage storage("test_");
    SimplePaymentGateway gw;
    ParkingController ctrl(&storage, &gw);

    User* student = ctrl.loginViaSSO("SSO-20255084");
    assert(student != nullptr && student->getRole() == "Student");
    assert(ctrl.loginViaSSO("SSO-INACTIVE") == nullptr);

    Visitor* v1 = ctrl.loginVisitorViaToken("TOKEN-GUEST-123", "2026-12-11");
    assert(v1 != nullptr && v1->getRole() == "Visitor");
    assert(ctrl.loginVisitorViaToken("TOKEN-GUEST-123", "2026-12-11") == nullptr);

    cout << "[PASS] AT-01, AT-02, AT-03: Authentication & Visitor Token (FR01)\n";
}

// AT-04 (FR02)
void testVehicleAndPermit() {
    clearTestFiles();
    CsvStorage storage("test_");
    SimplePaymentGateway gw;
    ParkingController ctrl(&storage, &gw);

    UniversityMember* student = dynamic_cast<UniversityMember*>(ctrl.loginViaSSO("SSO-20255084"));
    string vId = ctrl.registerVehicle(student->getUserId(), "abc-123", "Car");

    assert(ctrl.applyForPermit(student, vId, "Semester", "2026-12-11", "2027-06-01") == nullptr);
    assert(ctrl.approveVehicle(vId, true));

    ParkingPermit* permit = ctrl.applyForPermit(student, vId, "Semester", "2026-12-11", "2027-06-01");
    assert(permit != nullptr);
    assert(permit->isValidAt("2026-12-15"));
    assert(permit->getPlate() == "ABC123");

    cout << "[PASS] AT-04: Vehicle Registration, Approval & QR Permit (FR02)\n";
}

// AT-05 & AT-06 (FR03)
void testVisitorPasses() {
    clearTestFiles();
    CsvStorage storage("test_");
    SimplePaymentGateway gw;
    ParkingController ctrl(&storage, &gw);

    UniversityMember* staff = dynamic_cast<UniversityMember*>(ctrl.loginViaSSO("SSO-STAFF01"));
    VisitorPass* hostPass = ctrl.preRegisterVisitorByHost(staff, "guest@cu.edu.eg", "vis 999", "2026-12-11", "2026-12-12");
    assert(hostPass != nullptr && hostPass->calculateFee() == 0.0);

    Visitor* visitor = ctrl.loginVisitorViaToken("TOKEN-GUEST-123", "2026-12-11");
    VisitorPass* selfPass = ctrl.selfRegisterVisitorPass(visitor, "tmp 456", "2026-12-11", "2026-12-12");
    assert(selfPass != nullptr && selfPass->calculateFee() == 50.0);

    cout << "[PASS] AT-05, AT-06: Host Pre-Reg & Visitor Self-Reg Passes (FR03)\n";
}

// AT-07 to AT-10 (FR04-FR06)
void testGatesAndOccupancy() {
    clearTestFiles();
    CsvStorage storage("test_");
    SimplePaymentGateway gw;
    ParkingController ctrl(&storage, &gw);

    UniversityMember* student = dynamic_cast<UniversityMember*>(ctrl.loginViaSSO("SSO-20255084"));
    string vId = ctrl.registerVehicle(student->getUserId(), "ABC123", "Car");
    ctrl.approveVehicle(vId, true);
    ctrl.applyForPermit(student, vId, "Semester", "2026-12-11", "2027-06-01");

    assert(ctrl.findZone("Z-A")->getAvailableSpaces() == 150);

    GateLog ok = ctrl.processGateEntryANPR("G-1", "abc-123", 95.0, "2026-12-11");
    assert(ok.getDecision() == "Authorized");
    assert(ctrl.findZone("Z-A")->getAvailableSpaces() == 149);

    assert(ctrl.processGateExit("Z-A"));
    assert(ctrl.findZone("Z-A")->getAvailableSpaces() == 150);

    assert(ctrl.processGateEntryANPR("G-1", "NOPE99", 96.0, "2026-12-11").getDecision() == "Denied");

    GateLog low = ctrl.processGateEntryANPR("G-1", "ABC123", 60.0, "2026-12-11");
    assert(low.isFlagged() && low.getDecision() == "PendingGuardReview");
    assert(ctrl.resolveManualGateReview(low.getLogId(), true));
    assert(ctrl.findZone("Z-A")->getAvailableSpaces() == 149);

    cout << "[PASS] AT-07 to AT-10: Live Occupancy, ANPR Gate & Manual Fallback (FR04-FR06)\n";
}

// AT-11 to AT-14 (FR07-FR10)
void testCitationsAndAppeals() {
    clearTestFiles();
    CsvStorage storage("test_");
    SimplePaymentGateway gw;
    ParkingController ctrl(&storage, &gw);

    string cId = ctrl.issueCitation("XYZ789", "Z-A", "No Valid Permit", "2026-12-11");
    assert(ctrl.getCitations().back().getFineAmount() == 200.0);

    string aId = ctrl.submitAppeal(cId, "2026-12-11", "Permit was active");
    assert(!aId.empty());
    assert(ctrl.submitAppeal(cId, "2026-12-11", "Duplicate").empty());

    assert(!ctrl.reviewAppeal(aId, "Reduce", 100.0, ""));
    assert(ctrl.reviewAppeal(aId, "Reduce", 100.0, "First-time offense"));
    assert(ctrl.getCitations().back().getFineAmount() == 100.0);

    assert(ctrl.payFine(cId, "U1", "2026-12-11"));
    assert(ctrl.getCitations().back().getStatus() == "Paid");

    cout << "[PASS] AT-11 to AT-14: Citations, Appeals, Adjudication & Fine Payment (FR07-FR10)\n";
}

// AT-16 (FR11)
void testPolicyAndCsvPersistence() {
    clearTestFiles();
    {
        CsvStorage storage("test_");
        SimplePaymentGateway gw;
        ParkingController ctrl(&storage, &gw);
        assert(ctrl.configureZoneCapacity("Z-B", 350));
    }
    CsvStorage storage2("test_");
    SimplePaymentGateway gw2;
    ParkingController reloaded(&storage2, &gw2);
    assert(reloaded.findZone("Z-B")->getTotalCapacity() == 350);

    clearTestFiles();
    cout << "[PASS] AT-16: Zone Capacity Config & CSV Persistence (FR11)\n";
}

int main() {
    cout << "=== Running SCPMS Automated Acceptance Tests ===\n";
    testAuthentication();
    testVehicleAndPermit();
    testVisitorPasses();
    testGatesAndOccupancy();
    testCitationsAndAppeals();
    testPolicyAndCsvPersistence();
    cout << "\nALL 6 ACCEPTANCE TEST SUITES PASSED!\n";
    return 0;
}
