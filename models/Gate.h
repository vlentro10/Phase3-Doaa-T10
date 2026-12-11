#ifndef GATE_H
#define GATE_H

#include <string>
using namespace std;

class Gate {
private:
    string gateId;
    string zoneId;
    string locationName;
    string direction;
    bool isOnline;
    double confidenceThreshold; // Default 85%

public:
    Gate() : isOnline(true), confidenceThreshold(85.0) {}
    Gate(string id, string zId, string loc, string dir = "Entry",
         bool online = true, double threshold = 85.0)
        : gateId(id), zoneId(zId), locationName(loc), direction(dir),
          isOnline(online), confidenceThreshold(threshold) {}

    bool verifyPlate(string plateNumber, double confidence) const {
        return isOnline && !plateNumber.empty() && confidence >= confidenceThreshold;
    }

    bool verifyQR(string qrCode) const {
        return isOnline && qrCode.find("SCPMS-QR[") == 0;
    }

    void setOnline(bool online) { isOnline = online; }

    string getGateId() const { return gateId; }
    string getZoneId() const { return zoneId; }
    string getLocationName() const { return locationName; }
    bool getIsOnline() const { return isOnline; }
    double getConfidenceThreshold() const { return confidenceThreshold; }
};

class GateLog {
private:
    string logId;
    string gateId;
    string timestamp;
    string capturedPlate;
    double confidenceScore;
    string decision;
    bool flagged;

public:
    GateLog() : confidenceScore(0.0), flagged(false) {}
    GateLog(string id, string gId, string ts, string plate,
            double conf, string dec, bool isFlagged = false)
        : logId(id), gateId(gId), timestamp(ts), capturedPlate(plate),
          confidenceScore(conf), decision(dec), flagged(isFlagged) {}

    void flagForGuardReview() {
        flagged = true;
        decision = "PendingGuardReview";
    }

    void resolve(string finalDecision) {
        decision = finalDecision;
        flagged = false;
    }

    bool isFlagged() const { return flagged; }
    string getLogId() const { return logId; }
    string getGateId() const { return gateId; }
    string getCapturedPlate() const { return capturedPlate; }
    double getConfidenceScore() const { return confidenceScore; }
    string getDecision() const { return decision; }
};

#endif
