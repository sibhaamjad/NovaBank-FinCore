// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
#pragma once
#include "Account.h"

// Fixed deposit: 9% yearly profit on the principal, only full closure, 2% penalty if early.
class FixedDepositAccount : public Account {
private:
    int termMonths;
    int monthsElapsed;
    Money principal;

public:
    FixedDepositAccount(const std::string& id, const Customer* owner, Money opening, int pin, int term);

    bool withdraw(Money amount) override;
    Money calculateMonthlyInterest() const override;
    void applyMonthlyCharges() override;
    Money calculateTransferFee(Money amount) const override;
    std::string getAccountType() const override;

    int getMonthsElapsed() const;
};
