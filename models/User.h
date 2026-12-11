#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

// Base User (Abstract)
class User {
protected:
    string userId;
    string fullName;
    string email;
    string phoneNumber;

public:
    User(string id, string name, string mail, string phone)
        : userId(id), fullName(name), email(mail), phoneNumber(phone) {}

    virtual ~User() {}

    virtual string getRole() const = 0; // Polymorphism

    void updateContactInfo(string newEmail, string newPhone) {
        email = newEmail;
        phoneNumber = newPhone;
    }

    string getUserId() const { return userId; }
    string getFullName() const { return fullName; }
    string getEmail() const { return email; }
    string getPhoneNumber() const { return phoneNumber; }
};

class UniversityMember : public User {
private:
    string ssoId;
    string memberType; // Student or Staff
    string department;
    bool isActive;

public:
    UniversityMember(string id, string name, string mail, string phone,
                     string sso, string type, string dept, bool active = true)
        : User(id, name, mail, phone), ssoId(sso), memberType(type),
          department(dept), isActive(active) {}

    string getRole() const override { return memberType; }
    string getSsoId() const { return ssoId; }
    string getDepartment() const { return department; }
    bool isActiveMember() const { return isActive; }
    bool canSponsorVisitor() const { return isActive && memberType == "Staff"; }
};

class Visitor : public User {
private:
    string oneTimeToken;
    string tokenExpiresAt;
    bool tokenUsed;

public:
    Visitor(string id, string name, string mail, string phone,
            string token, string expiresAt)
        : User(id, name, mail, phone), oneTimeToken(token),
          tokenExpiresAt(expiresAt), tokenUsed(false) {}

    string getRole() const override { return "Visitor"; }
    string getOneTimeToken() const { return oneTimeToken; }

    bool isTokenValid(string currentDate) const {
        return !tokenUsed && currentDate <= tokenExpiresAt;
    }

    void markTokenUsed() { tokenUsed = true; }
};

class EnforcementOfficer : public User {
private:
    string badgeNumber;
    string assignedZone;

public:
    EnforcementOfficer(string id, string name, string mail, string phone,
                       string badge, string zone)
        : User(id, name, mail, phone), badgeNumber(badge), assignedZone(zone) {}

    string getRole() const override { return "EnforcementOfficer"; }
    string getBadgeNumber() const { return badgeNumber; }
    string getAssignedZone() const { return assignedZone; }
};

class SecuritySupervisor : public User {
private:
    string shift;

public:
    SecuritySupervisor(string id, string name, string mail, string phone, string sh)
        : User(id, name, mail, phone), shift(sh) {}

    string getRole() const override { return "SecuritySupervisor"; }
    string getShift() const { return shift; }
};

class ParkingAdministrator : public User {
private:
    string adminLevel;

public:
    ParkingAdministrator(string id, string name, string mail, string phone, string level)
        : User(id, name, mail, phone), adminLevel(level) {}

    string getRole() const override { return "ParkingAdministrator"; }
    string getAdminLevel() const { return adminLevel; }
};

#endif
