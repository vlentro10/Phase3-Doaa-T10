#ifndef PAYMENT_TRANSACTION_H
#define PAYMENT_TRANSACTION_H

#include <string>
using namespace std;

class PaymentTransaction {
private:
    string transactionId;
    string referenceId;
    double amount;
    string paymentType;
    string status;
    string paidAt;

public:
    PaymentTransaction() : amount(0.0) {}
    PaymentTransaction(string id, string refId, double amt,
                       string type, string st, string date)
        : transactionId(id), referenceId(refId), amount(amt),
          paymentType(type), status(st), paidAt(date) {}

    bool processPayment() {
        if (amount < 0.0) {
            status = "Failed";
            return false;
        }
        status = "Completed";
        return true;
    }

    bool refund(double refundAmount) {
        if (status != "Completed" || refundAmount <= 0.0 || refundAmount > amount) {
            return false;
        }
        status = "Refunded";
        return true;
    }

    string getTransactionId() const { return transactionId; }
    string getReferenceId() const { return referenceId; }
    double getAmount() const { return amount; }
    string getPaymentType() const { return paymentType; }
    string getStatus() const { return status; }
    string getPaidAt() const { return paidAt; }
};

#endif
