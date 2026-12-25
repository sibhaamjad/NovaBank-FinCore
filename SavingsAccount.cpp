// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include "SavingsAccount.h"
using namespace std;

SavingsAccount::SavingsAccount(const string& id, const Customer* own, Money opening, int pin)
    : Account(id, own, opening, pin) {
    outgoingThisMonth = 0;
}

// Withdraws the amount plus any fee; rejects without changing anything if funds are short.
bool SavingsAccount::withdraw(Money amount) {
    if (!(amount.getPaisa() > 0)) return false;

    Money fee = calculateTransferFee(amount);
    if (balance - amount - fee < getLowestAllowedBalance()) return false;

    balance -= amount;
    history.addTransaction("WITHDRAWAL", amount, balance, "", "withdrawal");

    if (fee.getPaisa() > 0) {
        balance -= fee;
        history.addTransaction("FEE", fee, balance, "", "outgoing fee");
    }
    outgoingThisMonth++;
    return true;
}

// 6% a year on the current balance, divided by 12 months.
Money SavingsAccount::calculateMonthlyInterest() const {
    if (balance.getPaisa() <= 0) return Money(0, 0);
    return balance * (0.06 / 12);
}

// Savings has no monthly charge, so this only resets the outgoing counter.
void SavingsAccount::applyMonthlyCharges() {
    outgoingThisMonth = 0;
}

// First 5 outgoing items are free, then Rs. 25 each.
Money SavingsAccount::calculateTransferFee(Money) const {
    if (outgoingThisMonth < 5) return Money(0, 0);
    return Money(25, 0);
}

string SavingsAccount::getAccountType() const {
    return "Savings";
}
// A transfer counts as one outgoing item.
void SavingsAccount::countOutgoingItem() {
    outgoingThisMonth++;
}

int SavingsAccount::getOutgoingThisMonth() const {
    return outgoingThisMonth;
}