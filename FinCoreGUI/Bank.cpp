// Sibha Amjad | Wajeeha Nasir | Section: FT 3A
#include <iostream>
#include "Bank.h"
#include "SavingsAccount.h"
#include "CurrentAccount.h"
#include "FixedDepositAccount.h"
using namespace std;

Bank::Bank() {
    accountCount = 0;
    customerCount = 0;
    loanCount = 0;
    nextSavingsNo = 1001;
    nextCurrentNo = 2001;
    nextFixedNo = 3001;
    nextRequestID = 1;
    for (int i = 0; i < 20; i++) accounts[i] = nullptr;
    for (int i = 0; i < 10; i++) customers[i] = nullptr;
    for (int i = 0; i < 10; i++) loans[i] = nullptr;
}

// Deletes the accounts and loans it created; customers are not deleted here.
Bank::~Bank() {
    for (int i = 0; i < accountCount; i++)
        delete accounts[i];
    for (int i = 0; i < loanCount; i++)
        delete loans[i];
}

// Adds a customer pointer unless the list is full or the ID already exists.
bool Bank::registerCustomer(Customer* c) {
    if (c == nullptr) return false;
    if (customerCount >= 10) {
        cout << "Cannot register customer: registry is full\n";
        return false;
    }
    for (int i = 0; i < customerCount; i++) {
        if (customers[i]->getID() == c->getID()) {
            cout << "Cannot register customer: ID already exists\n";
            return false;
        }
    }
    customers[customerCount] = c;
    customerCount++;
    return true;
}

// Creates the right account type with new and returns its ID (empty text if it failed).
string Bank::openAccount(const string& type, Customer* c, Money opening, int pin, int termMonths) {
    if (c == nullptr) return "";
    if (accountCount >= 20) {
        cout << "Cannot open account: bank is full\n";
        return "";
    }
    if (c->getAccountCount() >= 3) {
        cout << "Cannot open account: customer already has 3 accounts\n";
        return "";
    }
    if (!(opening.getPaisa() > 0)) {
        cout << "Cannot open account: opening amount must be above zero\n";
        return "";
    }

    Account* acc = nullptr;
    string id;
    if (type == "Savings") {
        id = "S-" + to_string(nextSavingsNo);
        acc = new SavingsAccount(id, c, opening, pin);
        nextSavingsNo++;
    } else if (type == "Current") {
        id = "CU-" + to_string(nextCurrentNo);
        acc = new CurrentAccount(id, c, opening, pin);
        nextCurrentNo++;
    } else if (type == "FixedDeposit") {
        id = "FD-" + to_string(nextFixedNo);
        acc = new FixedDepositAccount(id, c, opening, pin, termMonths);
        nextFixedNo++;
    } else {
        cout << "Cannot open account: unknown type\n";
        return "";
    }

    accounts[accountCount] = acc;
    accountCount++;
    c->addAccount(acc);
    return id;
}

// Linear search of the account array.
Account* Bank::findAccount(const string& id) const {
    for (int i = 0; i < accountCount; i++)
        if (accounts[i]->getID() == id) return accounts[i];
    return nullptr;
}

// Checks the PIN of one account (counts wrong attempts and locks like Account::verifyPIN).
bool Bank::verifyAccountPin(const string& accountID, int pin) {
    Account* a = findAccount(accountID);
    if (a == nullptr) return false;
    return a->verifyPIN(pin);
}

// Deposits into one account; false if the account is missing or the amount is rejected.
bool Bank::deposit(const string& accountID, Money amount) {
    Account* a = findAccount(accountID);
    if (a == nullptr) return false;
    return a->deposit(amount, "deposit");
}

// Withdraws from one account (the caller has already checked the PIN).
bool Bank::withdraw(const string& accountID, Money amount) {
    Account* a = findAccount(accountID);
    if (a == nullptr) return false;
    return a->withdraw(amount);
}

// Checks every rule first and only then moves the money (no PIN check here).
bool Bank::executeTransfer(const string& fromID, const string& toID, Money amount, string& reason) {
    Account* from = findAccount(fromID);
    Account* to = findAccount(toID);

    if (from == nullptr || to == nullptr) {
        reason = "account not found";
        return false;
    }
    if (from == to) {
        reason = "cannot transfer to the same account";
        return false;
    }
    if (!(amount.getPaisa() > 0)) {
        reason = "amount must be above zero";
        return false;
    }
    if (from->getAccountType() == "Fixed Deposit") {
        reason = "transfers out are not allowed";
        return false;
    }
    if (!from->transferOut(amount, toID)) {
        reason = "insufficient funds";
        return false;
    }
    to->transferIn(amount, fromID);
    return true;
}

// Transfer with PIN check.
bool Bank::transfer(const string& fromID, const string& toID, Money amount, int pin) {
    Account* from = findAccount(fromID);
    if (from == nullptr) {
        cout << "Transfer rejected: sender account not found\n";
        return false;
    }
    if (!from->verifyPIN(pin)) {
        cout << "Transfer rejected: wrong PIN or account locked\n";
        return false;
    }
    string reason;
    if (!executeTransfer(fromID, toID, amount, reason)) {
        cout << "Transfer rejected: " << reason << "\n";
        return false;
    }
    cout << "Transfer done: " << fromID << " -> " << toID << "\n";
    return true;
}

// Undoes the sender's last transfer that is not reversed yet.
bool Bank::undoLastTransfer(const string& accountID, int pin) {
    Account* from = findAccount(accountID);
    if (from == nullptr) {
        cout << "Undo rejected: account not found\n";
        return false;
    }
    if (!from->verifyPIN(pin)) {
        cout << "Undo rejected: wrong PIN or account locked\n";
        return false;
    }

    TxNode* t = from->getHistory().findLastTransfer();
    if (t == nullptr) {
        cout << "Undo rejected: no transfer to undo\n";
        return false;
    }
    Account* to = findAccount(t->counterpartyID);
    if (to == nullptr) {
        cout << "Undo rejected: receiver not found\n";
        return false;
    }

    Money amount = t->amount;
    Money giveBack = amount;
    TxNode* feeNode = from->getHistory().findByID(t->txID + 1);
    if (feeNode != nullptr && feeNode->type == "FEE")
        giveBack = giveBack + feeNode->amount;

    if (!to->debitReversal(amount, "transfer reversed")) {
        cout << "Undo rejected: receiver cannot return the money\n";
        return false;
    }
    from->creditReversal(giveBack, "transfer reversed");
    t->reversed = true;
    cout << "Transfer reversed\n";
    return true;
}

// Adds a payment to the schedule and returns its request ID.
int Bank::schedulePayment(const string& fromID, const string& toID, Money amount, const string& description) {
    PaymentRequest r = {nextRequestID, fromID, toID, amount, description, 0};
    schedule.schedule(r);
    nextRequestID++;
    return r.requestID;
}

bool Bank::cancelPayment(int requestID) {
    return schedule.cancelPayment(requestID);
}

void Bank::showSchedule() const {
    schedule.display();
}

// Runs the schedule in passes; a payment is dropped after 3 failed attempts.
void Bank::processEndOfDay() {
    cout << "=============== END OF DAY: PAYMENT SCHEDULE ===============\n";
    if (schedule.isEmpty()) {
        cout << "schedule empty\n";
        return;
    }

    int pass = 0;
    while (!schedule.isEmpty()) {
        pass++;
        cout << "--- pass " << pass << " ---\n";
        schedule.resetCursor();
        while (schedule.current() != nullptr) {
            PaymentRequest* r = schedule.current();
            string reason;
            cout << "P" << r->requestID << "  " << r->fromID << " -> " << r->toID << "  ";
            r->amount.display();
            cout << "  " << r->description << "  ";

            if (executeTransfer(r->fromID, r->toID, r->amount, reason)) {
                cout << "SUCCESS\n";
                schedule.removeCurrent();
            } else {
                r->attempts++;
                cout << "FAILED (attempt " << r->attempts << " of 3): " << reason;
                if (r->attempts == 3) {
                    cout << " - permanently failed, removed from schedule\n";
                    schedule.removeCurrent();
                } else {
                    cout << "\n";
                    schedule.advance();
                }
            }
        }
    }
    cout << "Schedule is empty after " << pass << " passes.\n";
}

// Interest, then charges, then the month-end snapshot, for every account through the base pointer.
void Bank::runMonthEnd() {
    for (int i = 0; i < accountCount; i++) {
        Money interest = accounts[i]->calculateMonthlyInterest();
        accounts[i]->creditInterest(interest);
        accounts[i]->applyMonthlyCharges();
        accounts[i]->recordMonthEnd();

        int removed = accounts[i]->getHistory().archiveKeepLast(50);
        if (removed > 0)
            cout << accounts[i]->getID() << ": archived " << removed << " old entries\n";
    }
}

// Average, highest, lowest and growth of the recorded month-end balances.
void Bank::balanceStatistics(const string& accountID) const {
    Account* a = findAccount(accountID);
    if (a == nullptr) {
        cout << "Account not found\n";
        return;
    }
    int m = a->getMonthsRecorded();
    if (m == 0) {
        cout << "No month-end balances recorded\n";
        return;
    }

    Money first = a->getMonthEndBalance(0);
    Money last = a->getMonthEndBalance(m - 1);
    Money sum;
    Money high = first;
    Money low = first;
    for (int i = 0; i < m; i++) {
        Money b = a->getMonthEndBalance(i);
        sum += b;
        if (high < b) high = b;
        if (b < low) low = b;
    }
    Money average = sum * (1.0 / m);

    cout << "Statistics for " << accountID << " (" << m << " months)\n";
    cout << "Average: ";
    average.display();
    cout << "\nHighest: ";
    high.display();
    cout << "\nLowest: ";
    low.display();
    cout << "\n";

    if (first.getPaisa() > 0) {
        double g = (last.toDouble() - first.toDouble()) / first.toDouble() * 100.0;
        if (g < 0) {
            cout << "Growth: -";
            g = -g;
        } else {
            cout << "Growth: ";
        }
        int hundredths = (int)(g * 100 + 0.5000001);
        cout << hundredths / 100 << ".";
        if (hundredths % 100 < 10) cout << "0";
        cout << hundredths % 100 << "%\n";
    }
}

// Approves a loan only if the principal is at most 5 times the average month-end balance.
bool Bank::applyForLoan(const string& accountID, Money principal, double ratePercent, int termMonths) {
    Account* a = findAccount(accountID);
    if (a == nullptr) {
        cout << "Loan rejected: account not found\n";
        return false;
    }
    if (a->getMonthsRecorded() < 3) {
        cout << "Loan rejected: fewer than 3 month-end balances recorded\n";
        return false;
    }
    if (termMonths < 6 || termMonths > 36) {
        cout << "Loan rejected: term must be 6 to 36 months\n";
        return false;
    }
    if (loanCount >= 10) {
        cout << "Loan rejected: loan list is full\n";
        return false;
    }

    int m = a->getMonthsRecorded();
    Money sum;
    for (int i = 0; i < m; i++)
        sum += a->getMonthEndBalance(i);
    Money limit = sum * (5.0 / m);

    if (limit < principal) {
        cout << "Loan rejected: limit is ";
        limit.display();
        cout << "\n";
        return false;
    }

    Loan* loan = new Loan(a, principal, ratePercent, termMonths);
    if (!loan->disburse()) {
        delete loan;
        cout << "Loan rejected\n";
        return false;
    }
    loans[loanCount] = loan;
    loanCount++;
    cout << "Loan approved (limit ";
    limit.display();
    cout << "), loan number " << loanCount << "\n";
    return true;
}

bool Bank::payNextInstallment(int loanNo) {
    if (loanNo < 1 || loanNo > loanCount) return false;
    return loans[loanNo - 1]->payNextInstallment();
}

void Bank::showLoanSchedule(int loanNo) const {
    if (loanNo < 1 || loanNo > loanCount) {
        cout << "Loan not found\n";
        return;
    }
    loans[loanNo - 1]->displaySchedule();
}

// Lists every account and the totals by type.
void Bank::printBankSummary() const {
    Money savings, current, fixed, total;
    cout << "=============== BANK SUMMARY ===============\n";
    for (int i = 0; i < accountCount; i++) {
        accounts[i]->display();
        cout << "\n";
        Money b = accounts[i]->getBalance();
        total += b;
        if (accounts[i]->getAccountType() == "Savings") savings += b;
        else if (accounts[i]->getAccountType() == "Current") current += b;
        else fixed += b;
    }
    cout << "Savings total: ";
    savings.display();
    cout << "\nCurrent total: ";
    current.display();
    cout << "\nFixed Deposit total: ";
    fixed.display();
    cout << "\nBANK TOTAL: ";
    total.display();
    cout << "\n";
}
