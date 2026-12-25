// Sibha Amjad | Wajeeha Nasir | Section: FT 3A
#pragma once

// Stores an amount in whole paisa so there are no rounding errors.
class Money {
private:
    int paisa;

public:
    Money();
    Money(int rupees, int paisaPart);

    void setFromDouble(double rupees);
    double toDouble() const;
    int getPaisa() const;

    Money operator+(const Money& other) const;
    Money operator-(const Money& other) const;
    void operator+=(const Money& other);
    void operator-=(const Money& other);
    Money operator*(double rate) const;

    bool operator==(const Money& other) const;
    bool operator<(const Money& other) const;
    bool operator>=(const Money& other) const;

    void display() const;
};
