// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#include "Customer.h"
using namespace std;

Customer::Customer(const string& id, const string& n, const string& ph) {
    customerID = id;
    name = n;
    phone = ph;
    cnic = "";
    accountCount = 0;
    for (int i = 0; i < 3; i++) linked[i] = nullptr;
}

// Accepts the CNIC only if it is exactly 13 digits.
bool Customer::setCNIC(const string& value) {
    if (value.size() != 13) return false;
    for (size_t i = 0; i < value.size(); i++)
        if (value[i] < '0' || value[i] > '9') return false;
    cnic = value;
    return true;
}

// Stores a pointer only; the customer does not own the account.
bool Customer::addAccount(Account* acc) {
    if (acc == nullptr || accountCount >= 3) return false;
    linked[accountCount] = acc;
    accountCount++;
    return true;
}

string Customer::getID() const { return customerID; }
string Customer::getName() const { return name; }
string Customer::getCNIC() const { return cnic; }
string Customer::getPhone() const { return phone; }
int Customer::getAccountCount() const { return accountCount; }

Account* Customer::getAccount(int index) const {
    if (index < 0 || index >= accountCount) return nullptr;
    return linked[index];
}