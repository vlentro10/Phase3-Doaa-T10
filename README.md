# Smart Campus Parking & Permit Management System (SCPMS) — Phase 3

**Cairo University — Faculty of Computers and Artificial Intelligence**  
**Course:** Software Engineering | **TA:** Doaa Ghaleb | **Team 10**

### Team Members
* Youssef Saber Abdelrahim Mohamed (20255084)
* Adham Ahmed Hamdy Kotb (20256007)
* Youssef Ahmed Ibrahim Metwally (20256014)
* Omar Moataz Abdel Moneim Sayed (20255019)
* Mostafa Gamal Attia Elashkar (20255034)

---

## Project Structure (MVC + OOP + SOLID)
```text
SCPMS-Phase3-Doaa-T10/
├── models/          # Core domain classes from Section 11 (User, Vehicle, AccessPass, ParkingZone, Gate, Citation, PaymentTransaction)
├── controllers/     # ParkingController.h (Business logic for FR01–FR12)
├── views/           # WebPortalView.h (Console menus separated from business logic)
├── storage/         # CsvStorage.h (IDataStore & IPaymentGateway interfaces + CSV file persistence)
├── main.cpp         # Entry point (Dependency Injection)
└── tests.cpp        # Automated Acceptance Tests (AT-01 to AT-16)
```

## OOP & SOLID Principles Applied
* **OOP:**
  * **Encapsulation:** Private data members with getters/setters and plate normalization (`Vehicle::normalizePlate`).
  * **Abstraction:** Abstract base classes `User` and `AccessPass` with pure virtual methods (`= 0`).
  * **Inheritance:** 5 `User` subclasses (`UniversityMember`, `Visitor`, `EnforcementOfficer`, `SecuritySupervisor`, `ParkingAdministrator`) and 2 `AccessPass` subclasses (`ParkingPermit`, `VisitorPass`).
  * **Polymorphism:** `vector<AccessPass*>` handles both `ParkingPermit` and `VisitorPass` dynamically in gate validation and fee calculation.
* **SOLID:**
  * **SRP:** Separate classes for Models, View, Controller, and CSV Storage.
  * **OCP & LSP:** Any new `AccessPass` subclass works in gate validation without modifying controller logic.
  * **ISP & DIP:** `ParkingController` depends on `IDataStore*` and `IPaymentGateway*` interfaces passed to its constructor.

## How to Compile & Run (One Command!)
```bash
# 1. Run the interactive prototype
g++ main.cpp -o scpms
./scpms

# 2. Run the automated acceptance tests (Bonus)
g++ tests.cpp -o tests
./tests
```
