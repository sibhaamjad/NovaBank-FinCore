// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include "Money.h"
#include "Account.h"

struct Installment {
    int number;
    Money dueAmount;
    Money principalPart;
    Money interestPart;
    Money outstandingAfter;
    bool paid;
};

// A loan with its repayment schedule stored in a fixed array of up to 36 installments.
class Loan {
private:
    Money principal;
    double annualRate;
    int termMonths;
    Account* account;
    Installment schedule[36];
    int installmentCount;

public:
    Loan(Account* acc, Money principal, double annualRatePercent, int termMonths);

    bool disburse();
    bool generateSchedule();
    bool payNextInstallment();
    void displaySchedule() const;
    Money getTotalInterest() const;
    int getInstallmentCount() const;
};
