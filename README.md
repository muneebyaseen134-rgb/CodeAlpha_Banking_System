# CodeAlpha Advanced Interactive Banking System

## 📌 Project Overview
This repository contains the source code for an **Advanced Interactive Banking System**, developed a C++ Project 

Unlike a standard hardcoded application, this project features a fully dynamic, user-driven console interface. It is built using advanced Object-Oriented Programming (OOP) principles, memory-safe pointer management, and C++ File I/O to ensure that all customer accounts and financial ledgers are saved persistently between sessions.

## 🚀 Key Features
* **Interactive Command Menu:** A fully user-defined interface allowing users to register customers, open accounts, and process transactions dynamically.
* **Customer & Account Linking:** Users can create distinct customer profiles (with unique IDs) and securely link multiple bank accounts to a single profile.
* **Core Financial Operations:** Processes deposits, withdrawals, and account-to-account fund transfers with built-in validation to prevent overdrafts.
* **Data Persistence (File I/O):** Every transaction is immediately saved to local `.txt` files. The system automatically loads account balances and transaction histories upon startup, ensuring zero data loss.
* **Memory Safety & Scalability:** Utilizes dynamic memory allocation and pointer-based vectors (`std::vector<Account*>`) to securely manage data without memory reallocation crashes.
* **Robust Error Handling:** Clears input buffers to prevent infinite loops if invalid data types are entered, and checks for duplicate IDs during registration.

## 🛠️ Technologies Used
* **Language:** C++
* **Concepts:** Object-Oriented Programming (Encapsulation, Classes), File Stream I/O (`<fstream>`), Dynamic Memory Management (Pointers), Standard Template Library (`std::vector`).

## ⚙️ How to Compile and Run
To run this project on your local machine, ensure you have a C++ compiler installed (like GCC or Clang).

1. **Clone the repository:**
   ```bash
   git clone [https://github.com/muneebyaseen134-rgb/CodeAlpha_Banking_System.git](https://github.com/muneebyaseen134-rgb/CodeAlpha_Banking_System.git)
