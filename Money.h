// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
// File: Money.h
#pragma once

class Money {
private:
    int paisa;                       // whole paisa: 1 rupee = 100 paisa

public:
    Money();
    Money(int rupees, int paisaPart);

    void setFromDouble(double rupees);   // rounds to nearest paisa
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

    void display() const;            // prints like Rs. 12,345.67
};
