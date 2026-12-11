#ifndef WEB_PORTAL_VIEW_H
#define WEB_PORTAL_VIEW_H

#include <iostream>
#include "../controllers/ParkingController.h"
using namespace std;

class WebPortalView {
private:
    ParkingController& controller;
    string today;

    void showAvailability() {
        cout << "\n--- Live Parking Availability (UC10 / FR04) ---\n";
        const vector<ParkingZone>& zones = controller.getZones();
        for (int i = 0; i < (int)zones.size(); i++) {
            cout << "  [" << zones[i].getZoneId() << "] " << zones[i].getZoneName()
                 << " | Free: " << zones[i].getAvailableSpaces()
                 << " / " << zones[i].getTotalCapacity()
                 << (zones[i].getIsFacultyOnly() ? " (Faculty Only)" : "") << "\n";
        }
    }

    void memberMenu(UniversityMember* member) {
        int ch = -1;
        while (ch != 0) {
            cout << "\n=== " << member->getRole() << " Dashboard (" << member->getFullName() << ") ===\n"
                 << "1. Register Vehicle (UC02)\n"
                 << "2. Apply for Parking Permit (UC04)\n"
                 << "3. View Live Parking Availability (UC10)\n"
                 << "4. View / Pay / Appeal Citations (UC12-UC14)\n";
            if (member->canSponsorVisitor()) cout << "5. Pre-Register Visitor as Staff Host (FR03)\n";
            cout << "0. Logout\nChoice: ";
            if (!(cin >> ch)) break;

            if (ch == 1) {
                string plate, type;
                cout << "Plate (e.g. ABC123): "; cin >> plate;
                cout << "Type (Car/Motorcycle): "; cin >> type;
                cout << ">> Registered: " << controller.registerVehicle(member->getUserId(), plate, type) << " (Pending Approval)\n";
            } else if (ch == 2) {
                string vId, tier;
                cout << "Approved Vehicle ID: "; cin >> vId;
                cout << "Tier (Semester/Annual): "; cin >> tier;
                ParkingPermit* p = controller.applyForPermit(member, vId, tier, today, "2027-06-01");
                if (p != nullptr) cout << ">> Permit Active! QR: " << p->getQrCode() << "\n";
                else cout << ">> Failed (make sure vehicle is Approved).\n";
            } else if (ch == 3) {
                showAvailability();
            } else if (ch == 4) {
                const vector<Citation>& list = controller.getCitations();
                for (int i = 0; i < (int)list.size(); i++) {
                    cout << "  " << list[i].getCitationId() << " | Plate: " << list[i].getCitedPlate()
                         << " | Fine: " << list[i].getFineAmount() << " EGP | " << list[i].getStatus() << "\n";
                }
                cout << "1. Pay Fine  2. Submit Appeal  0. Back: ";
                int sub; cin >> sub;
                if (sub == 1) {
                    string cId; cout << "Citation ID: "; cin >> cId;
                    cout << (controller.payFine(cId, member->getUserId(), today) ? ">> Paid!\n" : ">> Failed.\n");
                } else if (sub == 2) {
                    string cId, reason;
                    cout << "Citation ID: "; cin >> cId;
                    cout << "Reason: "; cin.ignore(); getline(cin, reason);
                    string aId = controller.submitAppeal(cId, today, reason);
                    cout << (!aId.empty() ? ">> Appeal Submitted: " + aId + "\n" : ">> Failed or duplicate.\n");
                }
            } else if (ch == 5 && member->canSponsorVisitor()) {
                string email, plate;
                cout << "Visitor Email: "; cin >> email;
                cout << "Temporary Plate: "; cin >> plate;
                VisitorPass* vp = controller.preRegisterVisitorByHost(member, email, plate, today, "2026-12-12");
                if (vp != nullptr) cout << ">> Visitor Pass Active! QR: " << vp->getQrCode() << "\n";
                else cout << ">> Failed.\n";
            }
        }
    }

    void visitorMenu() {
        string token;
        cout << "Enter One-Time Token (demo: TOKEN-GUEST-123): ";
        cin >> token;
        Visitor* v = controller.loginVisitorViaToken(token, today);
        if (v == nullptr) {
            cout << ">> Invalid or already-used token.\n";
            return;
        }
        string plate;
        cout << "Welcome " << v->getFullName() << "! Enter Temporary Plate: ";
        cin >> plate;
        VisitorPass* vp = controller.selfRegisterVisitorPass(v, plate, today, "2026-12-12");
        if (vp != nullptr) cout << ">> Visitor Pass Active! QR: " << vp->getQrCode() << "\n";
        else cout << ">> Registration failed.\n";
    }

    void officerMenu(EnforcementOfficer* officer) {
        int ch = -1;
        while (ch != 0) {
            cout << "\n=== Enforcement Officer (" << officer->getFullName() << ") ===\n"
                 << "1. ANPR Gate Entry Check (UC08 / FR05-FR06)\n"
                 << "2. Resolve Low-Confidence Guard Reviews (FR06)\n"
                 << "3. Issue Digital Citation (UC11 / FR07)\n0. Logout\nChoice: ";
            if (!(cin >> ch)) break;

            if (ch == 1) {
                string gId, plate; double conf;
                cout << "Gate ID (G-1/G-2/G-3): "; cin >> gId;
                cout << "Plate: "; cin >> plate;
                cout << "Confidence (0-100): "; cin >> conf;
                GateLog log = controller.processGateEntryANPR(gId, plate, conf, today);
                cout << ">> Decision: " << log.getDecision() << " (Log: " << log.getLogId() << ")\n";
            } else if (ch == 2) {
                const vector<GateLog>& logs = controller.getGateLogs();
                for (int i = 0; i < (int)logs.size(); i++) {
                    if (logs[i].isFlagged()) {
                        cout << "  " << logs[i].getLogId() << " | Plate: " << logs[i].getCapturedPlate()
                             << " | Conf: " << logs[i].getConfidenceScore() << "%\n";
                    }
                }
                string lId; int ok;
                cout << "Log ID (or 0): "; cin >> lId;
                if (lId != "0") {
                    cout << "Approve? (1=Yes, 0=No): "; cin >> ok;
                    cout << (controller.resolveManualGateReview(lId, ok == 1) ? ">> Done!\n" : ">> Not found.\n");
                }
            } else if (ch == 3) {
                string plate, zone, vType;
                cout << "Plate: "; cin >> plate;
                cout << "Zone (Z-A/Z-B/Z-V): "; cin >> zone;
                cout << "Violation Type: "; cin.ignore(); getline(cin, vType);
                cout << ">> Citation Issued: " << controller.issueCitation(plate, zone, vType, today) << "\n";
            }
        }
    }

    void adminMenu() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n=== Parking Administrator (UC03, UC19 / FR11) ===\n"
                 << "1. Approve / Reject Vehicles\n"
                 << "2. Configure Zone Capacity\n"
                 << "3. Live Occupancy Overview\n0. Logout\nChoice: ";
            if (!(cin >> ch)) break;

            if (ch == 1) {
                const vector<Vehicle>& list = controller.getVehicles();
                for (int i = 0; i < (int)list.size(); i++) {
                    cout << "  " << list[i].getVehicleId() << " | " << list[i].getPlateNumber()
                         << " | " << list[i].getApprovalStatus() << "\n";
                }
                string vId; int ok;
                cout << "Vehicle ID (or 0): "; cin >> vId;
                if (vId != "0") {
                    cout << "Approve? (1=Yes, 0=No): "; cin >> ok;
                    controller.approveVehicle(vId, ok == 1);
                    cout << ">> Updated!\n";
                }
            } else if (ch == 2) {
                string zId; int cap;
                cout << "Zone ID (Z-A/Z-B/Z-V): "; cin >> zId;
                cout << "New Capacity: "; cin >> cap;
                cout << (controller.configureZoneCapacity(zId, cap) ? ">> Updated!\n" : ">> Invalid.\n");
            } else if (ch == 3) {
                showAvailability();
            }
        }
    }

    void supervisorMenu() {
        cout << "\n=== Security Supervisor: Pending Appeals (UC15 / FR09) ===\n";
        const vector<Appeal>& list = controller.getAppeals();
        for (int i = 0; i < (int)list.size(); i++) {
            if (list[i].isPending()) {
                cout << "  " << list[i].getAppealId() << " | Citation: " << list[i].getCitationId()
                     << " | Reason: " << list[i].getReason() << "\n";
            }
        }
        string aId, dec, just; double newFine = 0.0;
        cout << "Appeal ID (or 0): "; cin >> aId;
        if (aId == "0") return;
        cout << "Decision (Uphold/Reduce/Waive): "; cin >> dec;
        if (dec == "Reduce") { cout << "New Fine: "; cin >> newFine; }
        cout << "Justification: "; cin.ignore(); getline(cin, just);
        cout << (controller.reviewAppeal(aId, dec, newFine, just) ? ">> Resolved!\n" : ">> Failed.\n");
    }

public:
    WebPortalView(ParkingController& ctrl) : controller(ctrl), today("2026-12-11") {}

    void run() {
        int ch = -1;
        while (ch != 0) {
            cout << "\n================================================\n"
                 << "  SCPMS - Smart Campus Parking Management\n"
                 << "================================================\n"
                 << "1. University SSO Login (UC01)\n"
                 << "2. Visitor Guest Portal (One-Time Token)\n"
                 << "3. View Live Parking Availability (UC10)\n"
                 << "0. Exit\nChoice: ";
            if (!(cin >> ch)) break;

            if (ch == 1) {
                cout << "Demo IDs: SSO-20255084 (Student), SSO-STAFF01 (Staff), SSO-INACTIVE (Blocked),\n"
                     << "          O1 (Officer), A1 (Admin), SUP1 (Supervisor)\n"
                     << "Enter SSO ID: ";
                string sso; cin >> sso;
                User* user = controller.loginViaSSO(sso);
                if (user == nullptr) {
                    cout << ">> Access Denied (Invalid ID or Inactive Account).\n";
                    continue;
                }
                if (user->getRole() == "Student" || user->getRole() == "Staff")
                    memberMenu(dynamic_cast<UniversityMember*>(user));
                else if (user->getRole() == "EnforcementOfficer")
                    officerMenu(dynamic_cast<EnforcementOfficer*>(user));
                else if (user->getRole() == "ParkingAdministrator")
                    adminMenu();
                else if (user->getRole() == "SecuritySupervisor")
                    supervisorMenu();
            } else if (ch == 2) {
                visitorMenu();
            } else if (ch == 3) {
                showAvailability();
            }
        }
    }
};

#endif
