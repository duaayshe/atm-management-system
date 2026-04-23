# ATM Management System

A console-based banking simulation developed in C. This project focuses on File I/O operations, Data Persistence, and Secure Transactional Logic. It provides a real-world example of how to manage a flat-file database using temporary buffers to ensure data integrity.

# Key Features

* **User Onboarding:** Dynamic account creation storing data in a structured text format.
* **Secure Authentication:** PIN-validated session access for all sensitive operations.
* **Core Banking Modules:**
  * **Balance Inquiry:** Real-time retrieval of account status.
  * **Cash Deposit:** Seamless balance updates with persistent storage.
  * **Cash Withdrawal:** Logic-gated transactions with automatic balance validation.
* **Data Persistence:** Full CRUD (Create, Read, Update) functionality using standard C file libraries.


# Technical Architecture

* **Language:** C (Standard C11)
* **Storage Engine:** Text-based flat-file database (accounts.txt).
* **Data Integrity:** Implements a Shadow Update pattern using temp.txt to prevent data corruption during write operations.

---

# Getting Started

# Prerequisites
* A C compiler (GCC, Clang, or MinGW).
* A terminal or command prompt.

# Installation and Execution
1. **Clone the Repository:**
   ```bash
   git clone [https://github.com/YOUR_USERNAME/atm-management-system.git](https://github.com/YOUR_USERNAME/atm-management-system.git)
   cd atm-management-system
