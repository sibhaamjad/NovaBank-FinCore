// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include <iostream>
#include <string>
#include "Bank.h"
using namespace std;

// Reads a whole number and asks again if letters are typed.
int readInt(const string& prompt) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number\n";
    }
}

// Reads a decimal number and asks again if letters are typed.
double readDouble(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            cin.ignore(1000, '\n');
            return x;
        }
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number\n";
    }
}

// Reads one word.
string readText(const string& prompt) {
    string s;
    cout << prompt;
    cin >> s;
    cin.ignore(1000, '\n');
    return s;
}

// Reads an amount in rupees and converts it to Money.
Money readMoney(const string& prompt) {
    double x = readDouble(prompt);
    Money m;
    m.setFromDouble(x);
    return m;
}

void showMenu() {
    cout << "\n=============== NOVABANK FINCORE ===============\n";
    cout << " 1  Add customer            12  Show last N entries\n";
    cout << " 2  Open account            13  Remove an entry\n";
    cout << " 3  Deposit                 14  Archive old entries\n";
    cout << " 4  Withdraw                15  Link check\n";
    cout << " 5  Transfer                16  Run month-end\n";
    cout << " 6  Undo last transfer      17  Balance statistics\n";
    cout << " 7  Schedule a payment      18  Apply for a loan\n";
    cout << " 8  Cancel a payment        19  Pay next installment\n";
    cout << " 9  Show schedule           20  Show loan schedule\n";
    cout << "10  Process end of day      21  Bank summary\n";
    cout << "11  Show statement           0  Exit\n";
}

int main() {
    Customer* customers[10];
    int customerCount = 0;
    Bank bank;

    int choice = -1;
    while (choice != 0) {
        showMenu();
        choice = readInt("Choose: ");

        if (choice == 1) {
            if (customerCount >= 10) {
                cout << "Customer list is full\n";
            }
            else {
                string id = readText("Customer ID: ");
                string name = readText("Name (one word): ");
                string phone = readText("Phone: ");
                string cnic = readText("CNIC (13 digits): ");
                Customer* c = new Customer(id, name, phone);
                if (!c->setCNIC(cnic))
                    cout << "CNIC not valid, left empty\n";
                if (bank.registerCustomer(c)) {
                    customers[customerCount] = c;
                    customerCount++;
                    cout << "Customer added\n";
                }
                else {
                    delete c;
                }
            }
        }
        else if (choice == 2) {
            string cid = readText("Customer ID: ");
            Customer* owner = nullptr;
            for (int i = 0; i < customerCount; i++)
                if (customers[i]->getID() == cid) owner = customers[i];

            if (owner == nullptr) {
                cout << "Customer not found\n";
            }
            else {
                int type = readInt("Type (1 Savings, 2 Current, 3 Fixed Deposit): ");
                Money opening = readMoney("Opening amount (Rs.): ");
                int pin = readInt("PIN: ");
                string id = "";
                if (type == 1) id = bank.openAccount("Savings", owner, opening, pin, 0);
                else if (type == 2) id = bank.openAccount("Current", owner, opening, pin, 0);
                else if (type == 3) {
                    int term = readInt("Term in months: ");
                    id = bank.openAccount("FixedDeposit", owner, opening, pin, term);
                }
                else cout << "Unknown type\n";
                if (id != "") cout << "Account opened: " << id << "\n";
            }
        }
        else if (choice == 3) {
            Account* acc = bank.findAccount(readText("Account ID: "));
            if (acc == nullptr) {
                cout << "Account not found\n";
            }
            else {
                Money amount = readMoney("Amount (Rs.): ");
                if (acc->deposit(amount, "deposit"))
                    cout << "Deposited\n";
                else
                    cout << "Deposit rejected\n";
            }
        }
        else if (choice == 4) {
            Account* acc = bank.findAccount(readText("Account ID: "));
            if (acc == nullptr) {
                cout << "Account not found\n";
            }
            else {
                int pin = readInt("PIN: ");
                Money amount = readMoney("Amount (Rs.): ");
                if (!acc->verifyPIN(pin))
                    cout << "Wrong PIN or account locked\n";
                else if (acc->withdraw(amount))
                    cout << "Withdrawn\n";
                else
                    cout << "Withdrawal rejected\n";
            }
        }
        else if (choice == 5) {
            string from = readText("From account: ");
            string to = readText("To account: ");
            Money amount = readMoney("Amount (Rs.): ");
            int pin = readInt("PIN: ");
            bank.transfer(from, to, amount, pin);
        }
        else if (choice == 6) {
            string id = readText("Account ID: ");
            int pin = readInt("PIN: ");
            bank.undoLastTransfer(id, pin);
        }
        else if (choice == 7) {
            string from = readText("From account: ");
            string to = readText("To account: ");
            Money amount = readMoney("Amount (Rs.): ");
            string desc = readText("Description (one word): ");
            int id = bank.schedulePayment(from, to, amount, desc);
            cout << "Payment scheduled, request ID " << id << "\n";
        }
        else if (choice == 8) {
            int id = readInt("Request ID: ");
            if (bank.cancelPayment(id))
                cout << "Payment cancelled\n";
            else
                cout << "Payment not found\n";
        }
        else if (choice == 9) {
            bank.showSchedule();
        }
        else if (choice == 10) {
            bank.processEndOfDay();
        }
        else if (choice == 11) {
            Account* acc = bank.findAccount(readText("Account ID: "));
            if (acc == nullptr) cout << "Account not found\n";
            else acc->getHistory().displayStatement();
        }
        else if (choice == 12) {
            Account* acc = bank.findAccount(readText("Account ID: "));
            if (acc == nullptr) {
                cout << "Account not found\n";
            }
            else {
                int n = readInt("How many entries: ");
                acc->getHistory().displayRecent(n);
            }
        }
        else if (choice == 13) {
            Account* acc = bank.findAccount(readText("Account ID: "));
            if (acc == nullptr) {
                cout << "Account not found\n";
            }
            else {
                int id = readInt("Transaction number to remove: ");
                if (acc->getHistory().removeByID(id))
                    cout << "Entry removed\n";
                else
                    cout << "Entry not found\n";
            }
        }
        else if (choice == 14) {
            Account* acc = bank.findAccount(readText("Account ID: "));
            if (acc == nullptr) {
                cout << "Account not found\n";
            }
            else {
                int cutoff = readInt("Remove entries with number below: ");
                int removed = acc->getHistory().archiveOlderThan(cutoff);
                cout << removed << " entries archived\n";
            }
        }
        else if (choice == 15) {
            Account* acc = bank.findAccount(readText("Account ID: "));
            if (acc == nullptr) {
                cout << "Account not found\n";
            }
            else if (acc->getHistory().validateLinks()) {
                cout << "Link check passed\n";
            }
            else {
                cout << "Link check FAILED\n";
            }
        }
        else if (choice == 16) {
            bank.runMonthEnd();
            cout << "Month-end done\n";
        }
        else if (choice == 17) {
            bank.balanceStatistics(readText("Account ID: "));
        }
        else if (choice == 18) {
            string id = readText("Account ID: ");
            Money principal = readMoney("Loan amount (Rs.): ");
            double rate = readDouble("Yearly rate (%): ");
            int term = readInt("Term in months (6 to 36): ");
            bank.applyForLoan(id, principal, rate, term);
        }
        else if (choice == 19) {
            int loanNo = readInt("Loan number: ");
            if (bank.payNextInstallment(loanNo))
                cout << "Installment paid\n";
            else
                cout << "Could not pay installment\n";
        }
        else if (choice == 20) {
            bank.showLoanSchedule(readInt("Loan number: "));
        }
        else if (choice == 21) {
            bank.printBankSummary();
        }
        else if (choice != 0) {
            cout << "Invalid choice\n";
        }
    }

    for (int i = 0; i < customerCount; i++)
        delete customers[i];

    cout << "Goodbye\n";
    return 0;
}