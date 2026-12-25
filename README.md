<div align="center">

# NovaBank FinCore

**Digital Banking, Payments and Lending Engine**

![C++11](https://img.shields.io/badge/C%2B%2B-11-00599C?logo=cplusplus&logoColor=white)
![Visual Studio 2026](https://img.shields.io/badge/Visual%20Studio-2026-5C2D91)
![GUI](https://img.shields.io/badge/GUI-Dear%20ImGui-444444)

</div>

---

## Overview

NovaBank FinCore models the core operations of a bank branch: account management, fund transfers, scheduled payments and lending. It was developed as a BS FinTech semester project in Object-Oriented Programming and Data Structures, and offers both a console application and a Windows graphical interface.

## Screenshots

### Account creation
![NovaBank FinCore home screen](screenshots/home.png)

### Transaction statement
![Transaction history for a savings account](screenshots/statement.png)

### Loan repayment schedule and balance history
![Loan repayment schedule with month-end balance chart](screenshots/loan.png)

## Features

| Module | Capabilities |
|---|---|
| **Accounts** | Savings, Current and Fixed Deposit accounts with distinct rules |
| **Transactions** | Deposits, withdrawals, transfers and undo of the latest transfer |
| **Payments** | Scheduled payments with up to three attempts |
| **Lending** | Loan approval and monthly instalment schedules |
| **Reporting** | Statements, month-end processing and balance statistics |
| **Security** | PIN verification and account locking after three failed attempts |

## Design Highlights

- **Object-oriented architecture:** an abstract `Account` class with polymorphic account types
- **Custom data structures:** hand-written linked lists, with no STL containers
- **Precise currency handling:** amounts stored as whole paisa to prevent rounding errors

## Getting Started

### Graphical interface (Windows)

1. Open `FinCoreGUI/FinCoreGUI.sln` in Visual Studio.
2. Select **Debug** and **x64**.
3. Press **Ctrl+F5**.

### Console application

```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o fincore
./fincore
```

## Authors

**[Sibha Amjad](https://github.com/sibhaamjad)** and **Wajeeha Nasir**

## Acknowledgements

The graphical interface uses [Dear ImGui](https://github.com/ocornut/imgui), including its example setup code. See `FinCoreGUI/LICENSE.txt`.
