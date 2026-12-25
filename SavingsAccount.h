// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include "Account.h"

// Savings account: 6% yearly profit, no overdraft, first 5 outgoing items a month are free.
class SavingsAccount : public Account {
private:
    int outgoingThisMonth;

public:
    SavingsAccount(const std::string& id, const Customer* owner, Money opening, int pin);

    bool withdraw(Money amount) override;
    Money calculateMonthlyInterest() const override;
    void applyMonthlyCharges() override;
    Money calculateTransferFee(Money amount) const override;
    std::string getAccountType() const override;
    void countOutgoingItem() override;
    int getOutgoingThisMonth() const;
};
