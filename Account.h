// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include <string>
#include "Money.h"
#include "TransactionHistory.h"

class Customer;

// Abstract base class: common data plus the rules every account type must supply.
class Account {
protected:
    std::string accountID;
    Money balance;
    const Customer* owner;
    int pinHash;
    int failedPinAttempts;
    bool locked;
    TransactionHistory history;
    Money monthEndBalance[12];
    int monthsRecorded;

    int hashPin(int pin) const;

public:
    Account(const std::string& id, const Customer* owner, Money opening, int pin);
    virtual ~Account();

    bool verifyPIN(int pin);
    void unlockAccount();
    bool deposit(Money amount, const std::string& note);
    bool creditInterest(Money amount);
    bool creditLoan(Money amount);
    bool payLoanInstallment(Money amount, int number);
    bool transferOut(Money amount, const std::string& toID);
    bool transferIn(Money amount, const std::string& fromID);
    bool creditReversal(Money amt, const std::string& note);
    bool debitReversal(Money amt, const std::string& note);
    void recordMonthEnd();

    virtual bool withdraw(Money amount) = 0;
    virtual Money calculateMonthlyInterest() const = 0;
    virtual void applyMonthlyCharges() = 0;
    virtual Money calculateTransferFee(Money amount) const = 0;
    virtual std::string getAccountType() const = 0;
    virtual Money getLowestAllowedBalance() const;
    virtual void countOutgoingItem();

    std::string getID() const;
    Money getBalance() const;
    bool isLocked() const;
    const Customer* getOwner() const;
    TransactionHistory& getHistory();
    int getMonthsRecorded() const;
    Money getMonthEndBalance(int index) const;

    bool operator<(const Account& other) const;
    void display() const;
};