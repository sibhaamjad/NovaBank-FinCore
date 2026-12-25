// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include <iostream>
#include "Loan.h"
using namespace std;

Loan::Loan(Account* acc, Money p, double annualRatePercent, int term) {
    account = acc;
    principal = p;
    annualRate = annualRatePercent;
    termMonths = term;
    installmentCount = 0;
}

// Deposits the loan into the account and then builds the schedule.
bool Loan::disburse() {
    if (termMonths < 6 || termMonths > 36) return false;
    if (account == nullptr) return false;
    if (!account->creditLoan(principal)) return false;
    return generateSchedule();
}

// Fills the array using the EMI formula; the last installment clears what is left.
bool Loan::generateSchedule() {
    if (termMonths < 6 || termMonths > 36) return false;

    double r = annualRate / 100.0 / 12.0;
    double growth = 1.0;
    for (int i = 0; i < termMonths; i++)
        growth = growth * (1.0 + r);

    double emiValue = principal.toDouble() * r * growth / (growth - 1.0);
    Money emi;
    emi.setFromDouble(emiValue);

    Money outstanding = principal;
    for (int i = 0; i < termMonths; i++) {
        Money interest = outstanding * r;
        Money principalPart = emi - interest;
        if (i == termMonths - 1)
            principalPart = outstanding;
        outstanding -= principalPart;

        schedule[i].number = i + 1;
        schedule[i].interestPart = interest;
        schedule[i].principalPart = principalPart;
        schedule[i].dueAmount = principalPart + interest;
        schedule[i].outstandingAfter = outstanding;
        schedule[i].paid = false;
    }
    installmentCount = termMonths;
    return true;
}

// Pays the first unpaid installment from the account.
bool Loan::payNextInstallment() {
    for (int i = 0; i < installmentCount; i++) {
        if (!schedule[i].paid) {
            if (!account->payLoanInstallment(schedule[i].dueAmount, schedule[i].number))
                return false;
            schedule[i].paid = true;
            return true;
        }
    }
    return false;
}

// Prints the whole schedule with a total interest line at the end.
void Loan::displaySchedule() const {
    for (int i = 0; i < installmentCount; i++) {
        cout << schedule[i].number << "  due ";
        schedule[i].dueAmount.display();
        cout << "  interest ";
        schedule[i].interestPart.display();
        cout << "  principal ";
        schedule[i].principalPart.display();
        cout << "  left ";
        schedule[i].outstandingAfter.display();
        if (schedule[i].paid) cout << "  PAID";
        cout << "\n";
    }
    cout << "Total interest: ";
    getTotalInterest().display();
    cout << "\n";
}

Money Loan::getTotalInterest() const {
    Money total;
    for (int i = 0; i < installmentCount; i++)
        total += schedule[i].interestPart;
    return total;
}

int Loan::getInstallmentCount() const {
    return installmentCount;
}