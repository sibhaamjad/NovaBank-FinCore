// Sibha Amjad | Wajeeha Nasir | Section: FT 3A
#pragma once
#include <string>
#include "Money.h"
#include "Customer.h"
#include "Account.h"
#include "PaymentSchedule.h"
#include "Loan.h"

// The bank owns the accounts and loans, only points to customers, and contains the payment schedule.
class Bank {
private:
    Account* accounts[20];
    int accountCount;
    Customer* customers[10];
    int customerCount;
    PaymentSchedule schedule;
    Loan* loans[10];
    int loanCount;

    int nextSavingsNo;
    int nextCurrentNo;
    int nextFixedNo;
    int nextRequestID;

    bool executeTransfer(const std::string& fromID, const std::string& toID,
                         Money amount, std::string& reason);

public:
    Bank();
    ~Bank();
    Bank(const Bank&) = delete;
    Bank& operator=(const Bank&) = delete;

    bool registerCustomer(Customer* c);
    std::string openAccount(const std::string& type, Customer* c, Money opening, int pin, int termMonths);
    Account* findAccount(const std::string& id) const;

    // Used by the GUI so that every money movement goes through the Bank.
    bool verifyAccountPin(const std::string& accountID, int pin);
    bool deposit(const std::string& accountID, Money amount);
    bool withdraw(const std::string& accountID, Money amount);

    bool transfer(const std::string& fromID, const std::string& toID, Money amount, int pin);
    bool undoLastTransfer(const std::string& accountID, int pin);

    int schedulePayment(const std::string& fromID, const std::string& toID,
                        Money amount, const std::string& description);
    bool cancelPayment(int requestID);
    void showSchedule() const;
    void processEndOfDay();

    void runMonthEnd();
    void balanceStatistics(const std::string& accountID) const;

    bool applyForLoan(const std::string& accountID, Money principal, double ratePercent, int termMonths);
    bool payNextInstallment(int loanNo);
    void showLoanSchedule(int loanNo) const;

    void printBankSummary() const;
};
