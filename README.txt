==========================================================================
 NovaBank FinCore - Digital Banking, Payments & Lending Engine
==========================================================================
 Course   : Object-Oriented Programming & Data Structures (C++)
 Program  : BS FinTech - Semester Project
 Students : Sibha Amjad
            Wajeeha Nasir
 Section  : FT 3A
 Language : C++11 (no external libraries)

--------------------------------------------------------------------------
 1. WHAT THIS PROJECT DOES
--------------------------------------------------------------------------
FinCore is a console-based banking core for a branch of NovaBank. It can:

  - Open Savings, Current and Fixed Deposit accounts, each with its own
    rules for interest, fees, overdraft and withdrawals.
  - Keep a permanent, ordered transaction history for every account, and
    show it as a full statement or as the last N entries.
  - Transfer money between accounts and undo the most recent transfer.
  - Accept scheduled payments and process them in passes at end of day,
    retrying failed payments up to 3 times.
  - Approve or reject loans and generate a monthly EMI schedule.
  - Run month-end processing (interest, charges, balance snapshots).
  - Show balance statistics and a bank-wide summary.

All amounts are in Pakistani Rupees (Rs.). Money is stored as whole paisa
inside the Money class, so there are no floating-point rounding errors in
balances.

--------------------------------------------------------------------------
 2. HOW TO COMPILE
--------------------------------------------------------------------------
Open a terminal in the folder that contains the .cpp files.

Option A - with make (Linux, macOS, or MinGW on Windows):
    make
This builds the program ./fincore. (On MinGW the command may be
mingw32-make.)

Option B - without make (any system with g++):
    g++ -std=c++11 -Wall -Wextra *.cpp -o fincore

Option C - Visual Studio (Windows):
    Open the file "OOP Lab Semester Project.vcxproj", then press Ctrl+F5
    (Start Without Debugging).

The code compiles with g++ -std=c++11 -Wall -Wextra with no warnings.

--------------------------------------------------------------------------
 3. HOW TO RUN
--------------------------------------------------------------------------
    ./fincore            (on Windows: fincore.exe)

A numbered menu appears. Type a number and press Enter. Type 0 to exit;
all memory is freed on exit. Typing letters where a number is expected
does not crash the program: the input is cleared and the menu returns.

Menu:
   1  Add customer              12  Show last N entries
   2  Open account              13  Remove an entry
   3  Deposit                   14  Archive old entries
   4  Withdraw                  15  Link check
   5  Transfer                  16  Run month-end
   6  Undo last transfer        17  Balance statistics
   7  Schedule a payment        18  Apply for a loan
   8  Cancel a payment          19  Pay next installment
   9  Show schedule             20  Show loan schedule
  10  Process end of day        21  Bank summary
  11  Show statement             0  Exit

Notes on input:
  - Customer name and payment description are read as ONE word
    (for example Ayesha, rent).
  - CNIC must be exactly 13 digits.
  - Account IDs are created automatically (S-1001, CU-2001, FD-3001, ...).
  - Amounts are typed in rupees (for example 25000).

--------------------------------------------------------------------------
 4. HOW TO REPRODUCE THE SECTION 7 TEST SCENARIO
--------------------------------------------------------------------------
Use the menu in this order:

  1) Add customers C101 (Ayesha) and C102 (Bilal).
  2) Open accounts:
        C101  Savings        Rs. 100,000   PIN 1234   -> S-1001
        C102  Current        Rs. 250,000   PIN 4321   -> CU-2001
        C101  Fixed Deposit  Rs. 200,000   PIN 5555   term 12 -> FD-3001
  3) Deposit 25,000 into S-1001.
  4) Withdraw 10,000 from S-1001.
  5) Transfer 30,000 from S-1001 to CU-2001, then Undo last transfer.
  6) Withdraw 275,000 from CU-2001 (rejected), then 255,000 (accepted,
     uses overdraft).
  7) Schedule three payments:
        S-1001 -> CU-2001   20,000    rent
        CU-2001 -> S-1001    5,000    refund
        S-1001 -> CU-2001  500,000    equipment
  8) Process end of day (option 10): the 500,000 payment fails 3 times and
     is removed.
  9) Run month-end (option 16).
 10) Show last 3 entries, full statement and link check for S-1001, then
     the bank summary.

Expected final balances:
     S-1001   Rs. 100,500.00
     CU-2001  Rs.   9,735.00
     FD-3001  Rs. 201,500.00
     BANK TOTAL Rs. 311,735.00

--------------------------------------------------------------------------
 5. MEMORY CHECK
--------------------------------------------------------------------------
With AddressSanitizer:
    make asan
or by hand:
    g++ -std=c++11 -g -fsanitize=address,undefined *.cpp -o fincore_asan
    ./fincore_asan

With valgrind (Linux):
    make valgrind

A clean run prints no error or leak report.

--------------------------------------------------------------------------
 6. SOURCE FILES
--------------------------------------------------------------------------
  Money.h / Money.cpp
      Exact currency type stored as whole paisa. Overloaded operators for
      arithmetic, comparison and formatted output (Rs. 12,345.67).

  Customer.h / Customer.cpp
      Customer identity (ID, name, phone, CNIC with validated setter).
      Keeps non-owning pointers to its accounts (association).

  Account.h / Account.cpp
      Abstract base class for all accounts. Holds balance, hashed PIN,
      failed-attempt counter, lock flag, TransactionHistory object
      (composition) and the month-end balance array. Has a virtual
      destructor.

  SavingsAccount.h / SavingsAccount.cpp
      6% yearly profit, first 5 outgoing items per month free, Rs. 25 each
      after that, no overdraft.

  CurrentAccount.h / CurrentAccount.cpp
      No interest, overdraft up to Rs. 20,000, Rs. 15 per transfer,
      Rs. 250 monthly maintenance fee.

  FixedDepositAccount.h / FixedDepositAccount.cpp
      9% yearly profit on principal, fixed term, no outgoing transfers,
      2% penalty on early closure.

  TransactionHistory.h / TransactionHistory.cpp
      Hand-written singly linked list (head and tail pointers) holding an
      account's history: append, statement, last-N view, find by ID,
      last-transfer scan, remove by ID, archive old entries, link check,
      total by type.

  PaymentSchedule.h / PaymentSchedule.cpp
      Hand-written singly linked list with a cursor and a trailing
      pointer for scheduled payments: schedule, cancel from any position,
      cursor traversal and removal of the current node.

  Loan.h / Loan.cpp
      Loan with a fixed array of installments (max 36), EMI schedule
      generation, installment payment and schedule display.

  Bank.h / Bank.cpp
      Facade used by main(). Owns the account array (20 accounts), keeps
      the customer registry (10 customers, not owned), contains the
      PaymentSchedule, and implements transfers, undo, end-of-day passes,
      polymorphic month-end, statistics, loans and bank summary.

  Main.cpp
      Menu-driven driver. Creates and deletes the Customer objects and
      talks to the Bank only.

  Makefile
      Build commands (see section 2 and section 5).

  OOP Lab Semester Project.vcxproj (+ .filters, .user)
      Visual Studio project files.

--------------------------------------------------------------------------
 7. DESIGN POINTS
--------------------------------------------------------------------------
  - Bank owns its accounts (new/delete) and deletes them in its
    destructor. Customers are NOT deleted by Bank or Account; the code
    that created them (main) deletes them.
  - No STL containers are used; both linked lists use raw pointers.
  - The month-end loop works through Account pointers and virtual
    functions only, with no type checks.
  - A rejected operation changes nothing: no balance change, no history
    entry, no fee.
  - Three wrong PIN entries in a row lock the account.

--------------------------------------------------------------------------
 8. OPTIONAL ELEMENTS (BONUS)
--------------------------------------------------------------------------
None attempted.
