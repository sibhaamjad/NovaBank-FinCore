// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include <string>
#include "Money.h"

struct PaymentRequest {
    int requestID;
    std::string fromID;
    std::string toID;
    Money amount;
    std::string description;
    int attempts;
};

struct PayNode {
    PaymentRequest req;
    PayNode* next;
};

// Singly linked list of scheduled payments with a cursor for walking and removing nodes.
class PaymentSchedule {
private:
    PayNode* head;
    PayNode* tail;
    PayNode* cursor;
    PayNode* prevCursor;
    int count;

public:
    PaymentSchedule();
    ~PaymentSchedule();
    PaymentSchedule(const PaymentSchedule&) = delete;
    PaymentSchedule& operator=(const PaymentSchedule&) = delete;

    void schedule(const PaymentRequest& r);
    bool cancelPayment(int requestID);
    void resetCursor();
    PaymentRequest* current();
    void advance();
    void removeCurrent();
    void display() const;
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
};
