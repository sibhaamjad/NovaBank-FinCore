// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include <iostream>
#include "TransactionHistory.h"
using namespace std;

int nextTxID = 1;

TransactionHistory::TransactionHistory() {
    head = nullptr;
    tail = nullptr;
    count = 0;
}

// Frees every node.
TransactionHistory::~TransactionHistory() {
    TxNode* cur = head;
    while (cur != nullptr) {
        TxNode* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
}

// Adds a new entry at the tail.
void TransactionHistory::addTransaction(const string& t, Money amt, Money balAfter,
    const string& other, const string& note) {
    TxNode* n = new TxNode;
    n->txID = nextTxID++;
    n->type = t;
    n->amount = amt;
    n->balanceAfter = balAfter;
    n->counterpartyID = other;
    n->note = note;
    n->reversed = false;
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

// Prints every entry from oldest to newest.
void TransactionHistory::displayStatement() const {
    if (head == nullptr) {
        cout << "no transactions\n";
        return;
    }
    for (TxNode* cur = head; cur != nullptr; cur = cur->next) {
        cout << "#" << cur->txID << "  " << cur->type << "  ";
        cur->amount.display();
        cout << "  balance ";
        cur->balanceAfter.display();
        if (cur->reversed) cout << "  (reversed)";
        cout << "\n";
    }
}

// Prints only the latest n entries.
void TransactionHistory::displayRecent(int n) const {
    if (head == nullptr) {
        cout << "no transactions\n";
        return;
    }
    int skip = count - n;
    if (skip < 0) skip = 0;

    TxNode* cur = head;
    for (int i = 0; i < skip; i++) cur = cur->next;

    for (; cur != nullptr; cur = cur->next) {
        cout << "#" << cur->txID << "  " << cur->type << "  ";
        cur->amount.display();
        cout << "  balance ";
        cur->balanceAfter.display();
        cout << "\n";
    }
}

TxNode* TransactionHistory::findByID(int txID) const {
    for (TxNode* cur = head; cur != nullptr; cur = cur->next)
        if (cur->txID == txID) return cur;
    return nullptr;
}

// Returns the last TRANSFER_OUT that is not reversed.
TxNode* TransactionHistory::findLastTransfer() const {
    TxNode* best = nullptr;
    for (TxNode* cur = head; cur != nullptr; cur = cur->next)
        if (cur->type == "TRANSFER_OUT" && !cur->reversed)
            best = cur;
    return best;
}

// Removes a node by ID using a trailing pointer.
bool TransactionHistory::removeByID(int txID) {
    TxNode* prev = nullptr;
    TxNode* cur = head;
    while (cur != nullptr && cur->txID != txID) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;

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

// Deletes entries from the head whose ID is below the cutoff.
int TransactionHistory::archiveOlderThan(int cutoffTxID) {
    int removed = 0;
    while (head != nullptr && head->txID < cutoffTxID) {
        TxNode* old = head;
        head = head->next;
        delete old;
        count--;
        removed++;
    }
    if (head == nullptr) tail = nullptr;
    return removed;
}

// Deletes the oldest entries until only the latest n are left.
int TransactionHistory::archiveKeepLast(int n) {
    int removed = 0;
    while (head != nullptr && count > n) {
        TxNode* old = head;
        head = head->next;
        delete old;
        count--;
        removed++;
    }
    if (head == nullptr) tail = nullptr;
    return removed;
}

// Checks that count, tail and tail->next are all consistent.
bool TransactionHistory::validateLinks() const {
    if (head == nullptr)
        return tail == nullptr && count == 0;

    int walked = 0;
    TxNode* cur = head;
    TxNode* last = nullptr;
    while (cur != nullptr) {
        walked++;
        last = cur;
        cur = cur->next;
    }
    return walked == count && last == tail && tail->next == nullptr;
}

Money TransactionHistory::totalByType(const string& t) const {
    Money total;
    for (TxNode* cur = head; cur != nullptr; cur = cur->next)
        if (cur->type == t) total += cur->amount;
    return total;
}