// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include "Account.h"

// Current account: no interest, Rs. 20,000 overdraft, Rs. 250 monthly fee, Rs. 15 per transfer.
class CurrentAccount : public Account {
private:
    Money overdraftLimit;

public:
    CurrentAccount(const std::string& id, const Customer* owner, Money opening, int pin);

    bool withdraw(Money amount) override;
    Money calculateMonthlyInterest() const override;
    void applyMonthlyCharges() override;
    Money calculateTransferFee(Money amount) const override;
    std::string getAccountType() const override;
    Money getLowestAllowedBalance() const override;
};
