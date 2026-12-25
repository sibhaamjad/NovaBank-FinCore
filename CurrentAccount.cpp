// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include "CurrentAccount.h"
using namespace std;

CurrentAccount::CurrentAccount(const string& id, const Customer* own, Money opening, int pin)
    : Account(id, own, opening, pin) {
    overdraftLimit = Money(20000, 0);
}

// Withdrawals are free but the balance cannot go below the overdraft limit.
bool CurrentAccount::withdraw(Money amount) {
    if (!(amount.getPaisa() > 0)) return false;
    if (balance - amount < getLowestAllowedBalance()) return false;

    balance -= amount;
    history.addTransaction("WITHDRAWAL", amount, balance, "", "withdrawal");
    return true;
}

// Current accounts earn no interest.
Money CurrentAccount::calculateMonthlyInterest() const {
    return Money(0, 0);
}

// Charges the Rs. 250 maintenance fee and records it.
void CurrentAccount::applyMonthlyCharges() {
    Money fee(250, 0);
    balance -= fee;
    history.addTransaction("FEE", fee, balance, "", "monthly maintenance fee");
}

// Every transfer costs Rs. 15.
Money CurrentAccount::calculateTransferFee(Money) const {
    return Money(15, 0);
}

string CurrentAccount::getAccountType() const {
    return "Current";
}

// The balance may go down to minus the overdraft limit.
Money CurrentAccount::getLowestAllowedBalance() const {
    return Money(0, 0) - overdraftLimit;
}