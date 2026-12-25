// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include <string>
#include "Money.h"

struct TxNode {
    int txID;
    std::string type;
    Money amount;
    Money balanceAfter;
    std::string counterpartyID;
    std::string note;
    bool reversed;
    TxNode* next;
};

// Singly linked list of transactions, oldest at head and newest at tail.
class TransactionHistory {
private:
    TxNode* head;
    TxNode* tail;
    int count;

public:
    TransactionHistory();
    ~TransactionHistory();
    TransactionHistory(const TransactionHistory&) = delete;
    TransactionHistory& operator=(const TransactionHistory&) = delete;

    void addTransaction(const std::string& t, Money amt, Money balAfter,
        const std::string& other, const std::string& note);
    void displayStatement() const;
    void displayRecent(int n) const;
    TxNode* findByID(int txID) const;
    TxNode* findLastTransfer() const;
    bool removeByID(int txID);
    int archiveOlderThan(int cutoffTxID);
    int archiveKeepLast(int n);
    bool validateLinks() const;
    Money totalByType(const std::string& t) const;
    int size() const { return count; }
};
