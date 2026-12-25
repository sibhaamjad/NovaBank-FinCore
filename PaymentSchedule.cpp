// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include <iostream>
#include "PaymentSchedule.h"
using namespace std;

PaymentSchedule::PaymentSchedule() {
    head = nullptr;
    tail = nullptr;
    cursor = nullptr;
    prevCursor = nullptr;
    count = 0;
}

// Frees every node.
PaymentSchedule::~PaymentSchedule() {
    PayNode* cur = head;
    while (cur != nullptr) {
        PayNode* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
}

// Adds a payment at the tail with 0 attempts.
void PaymentSchedule::schedule(const PaymentRequest& r) {
    PayNode* n = new PayNode;
    n->req = r;
    n->req.attempts = 0;
    n->next = nullptr;

    if (head == nullptr) {
        head = n;
        tail = n;
    }
    else {
        tail->next = n;
        tail = n;
    }
    count++;
}

// Removes a payment by ID from any position and keeps the cursor safe.
bool PaymentSchedule::cancelPayment(int requestID) {
    PayNode* prev = nullptr;
    PayNode* cur = head;
    while (cur != nullptr && cur->req.requestID != requestID) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;

    if (cursor == cur) cursor = cur->next;
    if (prevCursor == cur) prevCursor = prev;

    if (prev == nullptr)
        head = cur->next;
    else
        prev->next = cur->next;

    if (cur == tail)
        tail = prev;

    delete cur;
    count--;
    return true;
}

// Starts a new pass from the head.
void PaymentSchedule::resetCursor() {
    cursor = head;
    prevCursor = nullptr;
}

// Returns the payment under the cursor, or nullptr at the end of the pass.
PaymentRequest* PaymentSchedule::current() {
    if (cursor == nullptr) return nullptr;
    return &cursor->req;
}

// Moves the cursor forward and the trailing pointer behind it.
void PaymentSchedule::advance() {
    if (cursor == nullptr) return;
    prevCursor = cursor;
    cursor = cursor->next;
}

// Removes the node under the cursor; the cursor then points to the next node.
void PaymentSchedule::removeCurrent() {
    if (cursor == nullptr) return;

    PayNode* dead = cursor;
    if (prevCursor == nullptr)
        head = dead->next;
    else
        prevCursor->next = dead->next;

    if (dead == tail)
        tail = prevCursor;

    cursor = dead->next;
    delete dead;
    count--;
}

// Prints every payment in the order it was scheduled.
void PaymentSchedule::display() const {
    if (head == nullptr) {
        cout << "schedule empty\n";
        return;
    }
    for (PayNode* cur = head; cur != nullptr; cur = cur->next) {
        cout << "P" << cur->req.requestID << "  " << cur->req.fromID << " -> "
            << cur->req.toID << "  ";
        cur->req.amount.display();
        cout << "  " << cur->req.description
            << "  (attempts " << cur->req.attempts << ")\n";
    }
}