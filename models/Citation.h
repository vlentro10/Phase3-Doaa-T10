#ifndef CITATION_H
#define CITATION_H

#include <string>
using namespace std;

class Citation {
private:
    string citationId;
    string issuedAt;
    string citedPlate;
    string violationType;
    double fineAmount;
    string status;
    string zoneId;

public:
    Citation() : fineAmount(0.0) {}
    Citation(string id, string date, string plate, string vType,
             double fine, string st = "Unpaid", string zId = "Z-A")
        : citationId(id), issuedAt(date), citedPlate(plate),
          violationType(vType), fineAmount(fine), status(st), zoneId(zId) {}

    bool canAppeal(string currentDate) const {
        return status == "Unpaid" && currentDate >= issuedAt;
    }

    void adjustFine(double newAmount) {
        if (newAmount >= 0.0) fineAmount = newAmount;
        if (fineAmount == 0.0) status = "Waived";
    }

    void markAsPaid() { status = "Paid"; }
    void setStatus(string st) { status = st; }

    string getCitationId() const { return citationId; }
    string getIssuedAt() const { return issuedAt; }
    string getCitedPlate() const { return citedPlate; }
    string getViolationType() const { return violationType; }
    double getFineAmount() const { return fineAmount; }
    string getStatus() const { return status; }
    string getZoneId() const { return zoneId; }
};

class Appeal {
private:
    string appealId;
    string citationId;
    string submittedAt;
    string reason;
    string decision;
    string reviewerJustification;

public:
    Appeal() {}
    Appeal(string id, string citId, string date, string rsn)
        : appealId(id), citationId(citId), submittedAt(date),
          reason(rsn), decision("PendingReview"), reviewerJustification("") {}

    bool isPending() const { return decision == "PendingReview"; }

    bool recordDecision(string dec, string justification) {
        if (justification.empty()) return false;
        decision = dec;
        reviewerJustification = justification;
        return true;
    }

    string getAppealId() const { return appealId; }
    string getCitationId() const { return citationId; }
    string getReason() const { return reason; }
    string getDecision() const { return decision; }
    string getReviewerJustification() const { return reviewerJustification; }
};

#endif
