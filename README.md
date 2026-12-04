# Banking System

A C++ console application that combines a bank-management system with an ATM interface.

## Features

### Bank management
- Create, list, search, update, and delete client accounts.
- Deposit and withdrawal transactions.
- View total account balances.
- Manage system users.
- Role-based access through a permission mask.

### ATM
- Client login using an account number and PIN.
- Quick withdrawal with preset amounts.
- Normal withdrawal.
- Deposits.
- Balance inquiry.

## Repository structure

```text
Banking-System/
├── BankingSystem.cpp
├── include/
│   └── clsString.h
└── README.md
```

## Requirements

- Microsoft Visual C++ (Visual Studio) with C++11 support or later.
- Windows console environment. The current implementation uses Windows commands such as `system("cls")` and `system("pause>0")`.

## Build

From a Visual Studio Developer Command Prompt:

```bat
cl /EHsc /std:c++14 /I include BankingSystem.cpp
```

Run the executable from the directory in which you want the application data files to be stored. The program reads and writes `Clients.txt` and `Users.txt` in its working directory.

## Security and scope

This is an educational console project, not production banking software. Client PINs and user passwords are stored in plain-text files. It does not implement production-grade password hashing, encryption, database persistence, or transactional guarantees. Do not use real customer credentials or financial information.

## Author

Mahmoud EL-Sherif · [GitHub](https://github.com/Veloceon1)
