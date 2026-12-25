// Sibha Amjad | Wajeeha Nasir
// Section: FT,3A
// File: Money.cpp
#include <iostream>
#include "Money.h"
using namespace std;

Money::Money() {
    paisa = 0;
}

Money::Money(int rupees, int paisaPart) {
    paisa = rupees * 100 + paisaPart;
}

// Rounds to the nearest paisa (adds 0.5 before cutting off the decimals)
void Money::setFromDouble(double rupees) {
    double x = rupees * 100;
    if (x >= 0)
        paisa = (int)(x + 0.5);
    else
        paisa = (int)(x - 0.5);
}

double Money::toDouble() const {
    return paisa / 100.0;
}

int Money::getPaisa() const {
    return paisa;
}

Money Money::operator+(const Money& other) const {
    Money r;
    r.paisa = paisa + other.paisa;
    return r;
}

Money Money::operator-(const Money& other) const {
    Money r;
    r.paisa = paisa - other.paisa;
    return r;
}

void Money::operator+=(const Money& other) {
    paisa = paisa + other.paisa;
}

void Money::operator-=(const Money& other) {
    paisa = paisa - other.paisa;
}

// Multiply by a rate (e.g. 0.06), rounded to the nearest paisa
Money Money::operator*(double rate) const {
    Money r;
    double x = paisa * rate;
    if (x >= 0)
        r.paisa = (int)(x + 0.5);
    else
        r.paisa = (int)(x - 0.5);
    return r;
}

bool Money::operator==(const Money& other) const {
    return paisa == other.paisa;
}

bool Money::operator<(const Money& other) const {
    return paisa < other.paisa;
}

bool Money::operator>=(const Money& other) const {
    return paisa >= other.paisa;
}

// Prints like Rs. 12,345.67 (with commas and 2 decimals)
void Money::display() const {
    int p = paisa;
    cout << "Rs. ";
    if (p < 0) {
        cout << "-";
        p = -p;
    }
    int rupees = p / 100;
    int cents = p % 100;

    int millions = rupees / 1000000;
    int thousands = (rupees / 1000) % 1000;
    int units = rupees % 1000;

    if (millions > 0) {
        cout << millions << ",";
        if (thousands < 100) cout << "0";
        if (thousands < 10) cout << "0";
        cout << thousands << ",";
        if (units < 100) cout << "0";
        if (units < 10) cout << "0";
        cout << units;
    }
    else if (thousands > 0) {
        cout << thousands << ",";
        if (units < 100) cout << "0";
        if (units < 10) cout << "0";
        cout << units;
    }
    else {
        cout << units;
    }

    cout << ".";
    if (cents < 10) cout << "0";
    cout << cents;
}