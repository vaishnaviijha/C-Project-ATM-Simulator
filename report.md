

---

# **REPORT ON WORKING OF ATM SIMULATOR**

### **Submitted By:**

*Vaishnavi Kumari ; SAP ID:590029048 and Omkareshwar Chaubey SAP ID: 590025556*

---

## **1. Introduction**

An Automated Teller Machine (ATM) Simulator is a software-based system designed to imitate the essential functionalities of a real-world ATM. It allows users to perform common banking operations such as creating accounts, depositing money, withdrawing cash, transferring funds, checking balances, and viewing mini-statements.

This project was implemented using the **C Programming Language**, applying major concepts such as:

* Functions
* Pointers
* Dynamic Memory Allocation
* Structures
* File Handling
* Arrays
* String Handling
* Decision-making and Loops
* Time and Date Libraries
* Mathematical Calculations (interest computation)

The objective of this simulator is to provide a realistic banking experience while demonstrating usage of core C concepts.

---

## **2. Objectives of the ATM Simulator**

* To simulate the working of an ATM machine using C
* To create and manage multiple bank accounts
* To authenticate users using Account ID and PIN
* To perform transactions securely
* To store account data permanently using files
* To maintain transaction history (mini-statement)
* To demonstrate practical implementation of several C libraries

---

## **3. System Overview**

The ATM Simulator is a **menu-driven program** that allows users to choose from various options. It consists of two primary sections:

### **A. Main Menu**

Accessible before login. It includes:

1. **Create Account**
2. **Login to Existing Account**
3. **Exit**

### **B. User Menu** (after login)

1. Check Balance
2. Deposit
3. Withdraw
4. Transfer Funds
5. Mini-Statement
6. Change PIN
7. Interest Calculation
8. Logout

---

## **4. Data Structures Used**

### **4.1 Account Structure**

```c
typedef struct {
    unsigned int acct_id;
    char name[64];
    int pin;
    double balance;
    time_t created;
    Transaction *mini_head;
    int mini_count;
} Account;
```

This structure stores all details related to a customer’s bank account.

---

### **4.2 Transaction Structure**

```c
typedef struct Transaction {
    int type;
    double amount;
    time_t t;
    char note[128];
    struct Transaction *next;
} Transaction;
```

Used for creating a **linked list** of recent transactions (mini-statement).

---

## **5. Key Functionalities and Their Working**

### **5.1 Account Creation**

* User provides Name, PIN, and initial deposit.
* A unique Account ID is generated.
* Account details are stored in memory and saved to file (`accounts.db`).

### **5.2 Authentication**

* User enters Account ID and PIN.
* The system checks credentials using `authenticate()` function.
* If valid, the user enters the account menu.

---

### **5.3 Deposit Operation**

* User enters the amount.
* Balance is increased.
* A deposit transaction is recorded.
* Updated data is saved to file.

---

### **5.4 Withdrawal Operation**

* User enters amount.
* System checks if balance is sufficient.
* If yes, amount is deducted and withdrawal transaction is saved.

---

### **5.5 Fund Transfer**

* User enters target Account ID and amount.
* System ensures target account exists and sufficient balance is available.
* Balance is deducted from sender and added to receiver.
* Both accounts receive transaction entries.

---

### **5.6 Mini-Statement**

Displays the last **10 transactions** including:

* Date & Time
* Type (Deposit, Withdraw, Transfer)
* Amount
* Note

Uses a **linked list** to store and retrieve transactions.

---

### **5.7 Change PIN**

* User enters old PIN for verification.
* Enters new PIN.
* PIN is updated and saved to file.

---

### **5.8 Interest Calculation (using math.h)**

The function:

```
A = P * (1 + r/100/12)^months
```

APplies compound interest to the account balance.

---

## **6. File Handling**

File handling ensures data is preserved between runs.

### **6.1 accounts.db**

Stores account information in binary format:

* Account ID
* Name
* PIN
* Balance
* Creation Time

### **6.2 txns.log**

Stores full transaction logs in text format:

```
2025-01-02 18:33:10 | acct:123456 | DEPOSIT | 2000 | Salary credit
```

---

## **7. Use of Standard Libraries**

| Library      | Usage                                                      |
| ------------ | ---------------------------------------------------------- |
| **stdio.h**  | Input/output (printf, scanf, file operations)              |
| **stdlib.h** | Memory allocation (malloc, free), random number generation |
| **ctype.h**  | Character conversion (toupper, isdigit)                    |
| **math.h**   | Interest calculations using `pow()`                        |
| **assert.h** | Program consistency checks                                 |
| **time.h**   | Timestamps for accounts and transactions                   |
| **stdarg.h** | Variable argument functions for debug logs                 |
| **string.h** | String copying, comparison, tokenization                   |

The project demonstrates extensive practical usage of these libraries.

---

## **8. Security Features**

* PIN verification
* Unique Account IDs
* No direct access to account memory
* File encryption-ready structure
* Bounds checking using `assert()`

Although simplified, it models basic ATM security checks.

---

## **9. Conclusion**

The ATM Simulator is a complete banking system implemented in C, showcasing practical applications of:

* Structures
* Dynamic Memory
* File Operations
* Pointer Manipulation
* Linked Lists
* Date and Time Handling
* Mathematical functions
* Robust input validation

It successfully simulates the real-world ATM environment and serves as an excellent demonstration of intermediate-to-advanced C programming concepts.

---

## **10. References**

* ANSI C Standard Library Documentation
* “Programming in C” by E. Balagurusamy
* Online GCC & C99 Compiler References
* StackOverflow (for troubleshooting and function implementations)

---

