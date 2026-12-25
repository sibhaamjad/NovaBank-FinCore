// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include "FixedDepositAccount.h"
using namespace std;

FixedDepositAccount::FixedDepositAccount(const string& id, const Customer* own, Money opening, int pin, int term)
    : Account(id, own, opening, pin) {
    termMonths = term;
    monthsElapsed = 0;
    principal = opening;
}

// Only the full balance can be withdrawn; closing early costs a 2% penalty.
bool FixedDepositAccount::withdraw(Money amount) {
    if (!(amount == balance)) return false;

    if (monthsElapsed < termMonths) {
        Money penalty = balance * 0.02;
        balance -= penalty;
        history.addTransaction("FEE", penalty, balance, "", "early closure penalty");
    }

    Money payout = balance;
    balance = Money(0, 0);
    history.addTransaction("WITHDRAWAL", payout, balance, "", "account closed");
    return true;
}

// 9% a year on the principal only, divided by 12 months.
Money FixedDepositAccount::calculateMonthlyInterest() const {
    return principal * (0.09 / 12);
}

// No charges here; this only counts one more month of the term.
void FixedDepositAccount::applyMonthlyCharges() {
    monthsElapsed++;
}

// Transfers out are not allowed, so no fee is defined.
Money FixedDepositAccount::calculateTransferFee(Money) const {
    return Money(0, 0);
}

string FixedDepositAccount::getAccountType() const {
    return "Fixed Deposit";
}

int FixedDepositAccount::getMonthsElapsed() const {
    return monthsElapsed;
}