# NovaBank FinCore

**Digital Banking, Payments and Lending Engine**

NovaBank FinCore is a C++11 application that models the core operations of a bank branch. It was developed as a semester project for Object-Oriented Programming and Data Structures (BS FinTech).

## Features

| Area | Capabilities |
|---|---|
| Accounts | Savings, Current and Fixed Deposit, each with its own interest, fee and withdrawal rules |
| Payments | Deposits, withdrawals, transfers with undo, scheduled payments with up to three attempts |
| Lending | Loan approval and monthly EMI schedules |
| Reporting | Account statements, month-end processing, balance statistics and bank summary |
| Security | PIN verification with account lock after three failed attempts |

## Technical Design

- **Object-oriented design:** an abstract `Account` base class with polymorphic account types
- **Data structures:** hand-written singly linked lists for transaction history and payment scheduling, without STL containers
- **Accuracy:** money is stored as whole paisa to avoid floating-point rounding errors

## Getting Started

### Console application

```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o fincore
./fincore
```

### Graphical interface (Windows)

The GUI uses [Dear ImGui](https://github.com/ocornut/imgui) with DirectX 11. Open `FinCoreGUI/FinCoreGUI.sln` in Visual Studio and follow `FinCoreGUI/HOW_TO_RUN.txt`.

## Authors

- [Sibha Amjad](https://github.com/sibhaamjad)
- Wajeeha Nasir

## Acknowledgements

Dear ImGui and its example setup code are third-party work; see `FinCoreGUI/LICENSE.txt`.
