// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include <iostream>
#include "Account.h"
#include "Customer.h"
using namespace std;

// Records the opening balance as the first history entry.
Account::Account(const string& id, const Customer* own, Money opening, int pin) {
    accountID = id;
    owner = own;
    balance = opening;
    pinHash = hashPin(pin);
    failedPinAttempts = 0;
    locked = false;
    monthsRecorded = 0;
    history.addTransaction("OPENING", opening, balance, "", "account opened");
}

Account::~Account() {
}

// Simple hash for learning; a real bank would use a salted hash like bcrypt or Argon2.
int Account::hashPin(int pin) const {
    return (pin * 31 + 7) % 10007;
}

// Three wrong PINs in a row lock the account.
bool Account::verifyPIN(int pin) {
    if (locked) return false;
    if (hashPin(pin) == pinHash) {
        failedPinAttempts = 0;
        return true;
    }
    failedPinAttempts++;
    if (failedPinAttempts >= 3) locked = true;
    return false;
}

void Account::unlockAccount() {
    locked = false;
    failedPinAttempts = 0;
}

bool Account::deposit(Money amount, const string& note) {
    if (!(amount.getPaisa() > 0)) return false;
    balance += amount;
    history.addTransaction("DEPOSIT", amount, balance, "", note);
    return true;
}

// Adds monthly interest and records an INTEREST entry.
bool Account::creditInterest(Money amount) {
    if (!(amount.getPaisa() > 0)) return false;
    balance += amount;
    history.addTransaction("INTEREST", amount, balance, "", "monthly interest");
    return true;
}

// Adds a loan amount and records a LOAN_DISBURSAL entry.
bool Account::creditLoan(Money amount) {
    if (!(amount.getPaisa() > 0)) return false;
    balance += amount;
    history.addTransaction("LOAN_DISBURSAL", amount, balance, "", "loan disbursed");
    return true;
}

// Pays one loan installment with no fee and records a LOAN_REPAYMENT entry.
bool Account::payLoanInstallment(Money amount, int number) {
    if (!(amount.getPaisa() > 0)) return false;
    if (balance - amount < getLowestAllowedBalance()) return false;
    balance -= amount;
    history.addTransaction("LOAN_REPAYMENT", amount, balance, "", "loan installment " + to_string(number));
    return true;
}

// Gives money back after a reversed transfer.
bool Account::creditReversal(Money amt, const string& note) {
    if (!(amt.getPaisa() > 0)) return false;
    balance += amt;
    history.addTransaction("REVERSAL", amt, balance, "", note);
    return true;
}

// Takes money back with no fee, but never below the lowest allowed balance.
bool Account::debitReversal(Money amt, const string& note) {
    if (!(amt.getPaisa() > 0)) return false;
    if (balance - amt < getLowestAllowedBalance()) return false;
    balance -= amt;
    history.addTransaction("REVERSAL", amt, balance, "", note);
    return true;
}

// Sends money out with the transfer fee; changes nothing if the funds are short.
bool Account::transferOut(Money amount, const string& toID) {
    if (!(amount.getPaisa() > 0)) return false;

    Money fee = calculateTransferFee(amount);
    if (balance - amount - fee < getLowestAllowedBalance()) return false;

    balance -= amount;
    history.addTransaction("TRANSFER_OUT", amount, balance, toID, "transfer");
    if (fee.getPaisa() > 0) {
        balance -= fee;
        history.addTransaction("FEE", fee, balance, "", "transfer fee");
    }
    countOutgoingItem();
    return true;
}

// Receives money from another account.
bool Account::transferIn(Money amount, const string& fromID) {
    if (!(amount.getPaisa() > 0)) return false;
    balance += amount;
    history.addTransaction("TRANSFER_IN", amount, balance, fromID, "transfer");
    return true;
}

// Does nothing by default; Savings overrides it to count outgoing items.
void Account::countOutgoingItem() {
}

// Saves the current balance as the next month-end snapshot.
void Account::recordMonthEnd() {
    if (monthsRecorded < 12) {
        monthEndBalance[monthsRecorded] = balance;
        monthsRecorded++;
    }
}

// Default rule is that the balance cannot go below zero.
Money Account::getLowestAllowedBalance() const {
    return Money(0, 0);
}

string Account::getID() const { return accountID; }
Money Account::getBalance() const { return balance; }
bool Account::isLocked() const { return locked; }
const Customer* Account::getOwner() const { return owner; }
TransactionHistory& Account::getHistory() { return history; }
int Account::getMonthsRecorded() const { return monthsRecorded; }

Money Account::getMonthEndBalance(int index) const {
    if (index < 0 || index >= monthsRecorded) return Money(0, 0);
    return monthEndBalance[index];
}

// Compares two accounts by balance.
bool Account::operator<(const Account& other) const {
    return balance < other.balance;
}

// One-line summary of the account.
void Account::display() const {
    cout << accountID << "  " << getAccountType() << "  ";
    balance.display();
}