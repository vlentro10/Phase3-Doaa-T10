#ifndef PARKING_ZONE_H
#define PARKING_ZONE_H

#include <string>
using namespace std;

class ParkingZone {
private:
    string zoneId;
    string zoneName;
    int totalCapacity;
    int currentOccupancy;
    bool isFacultyOnly;

public:
    ParkingZone() : totalCapacity(0), currentOccupancy(0), isFacultyOnly(false) {}
    ParkingZone(string id, string name, int cap, int occ = 0, bool facultyOnly = false)
        : zoneId(id), zoneName(name), totalCapacity(cap),
          currentOccupancy(occ), isFacultyOnly(facultyOnly) {}

    // Live free spaces (FR04)
    int getAvailableSpaces() const {
        int freeSpaces = totalCapacity - currentOccupancy;
        return (freeSpaces > 0) ? freeSpaces : 0;
    }

    void recordEntry() {
        if (currentOccupancy < totalCapacity) currentOccupancy++;
    }

    void recordExit() {
        if (currentOccupancy > 0) currentOccupancy--;
    }

    bool setTotalCapacity(int newCap) {
        if (newCap < currentOccupancy || newCap < 0) return false;
        totalCapacity = newCap;
        return true;
    }

    string getZoneId() const { return zoneId; }
    string getZoneName() const { return zoneName; }
    int getTotalCapacity() const { return totalCapacity; }
    int getCurrentOccupancy() const { return currentOccupancy; }
    bool getIsFacultyOnly() const { return isFacultyOnly; }
};

#endif
