// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include <string>

class Account;

// Holds customer details and non-owning pointers to up to 3 accounts.
class Customer {
private:
    std::string customerID;
    std::string name;
    std::string cnic;
    std::string phone;
    Account* linked[3];
    int accountCount;

public:
    Customer(const std::string& id, const std::string& name, const std::string& phone);

    bool setCNIC(const std::string& value);
    bool addAccount(Account* acc);

    std::string getID() const;
    std::string getName() const;
    std::string getCNIC() const;
    std::string getPhone() const;
    int getAccountCount() const;
    Account* getAccount(int index) const;
};
