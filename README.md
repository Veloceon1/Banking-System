# Banking System

A C++ console application that combines a bank-management system with an ATM interface.
Built as an educational project to practice file handling, menu-driven design, and a bitwise permission system.

> **Scope:** this is a learning project, not production banking software. See [Security and scope](#security-and-scope).

<!--
## Screenshots
Add real screenshots to docs/screenshots/ and uncomment:

![Main menu](docs/screenshots/main-menu.png)
![ATM](docs/screenshots/atm.png)
![Permissions](docs/screenshots/permissions.png)
-->

## Features

### Bank management
- Create, list, search, update, and delete client accounts.
- Deposit and withdrawal transactions.
- View total account balances.
- Manage system users.
- Role-based access through a permission mask (bitwise flags).

### ATM
- Client login using an account number and PIN.
- Quick withdrawal with preset amounts.
- Normal withdrawal.
- Deposits.
- Balance inquiry.

## Quick start

The program stores data in `Clients.txt` and `Users.txt` in its working directory. These files are git-ignored, so a fresh clone has none, and without a user you cannot log in. Start from the demo files:

```
copy Users.example.txt Users.txt
copy Clients.example.txt Clients.txt
```

(`cp` instead of `copy` on Linux/macOS.)

Demo credentials (fake data, for trying the app only):

| Role | Login |
| --- | --- |
| Bank Management | username `admin`, password `1234` (full access) |
| ATM | account `A101`, PIN `1111` |
| ATM | account `A102`, PIN `2222` |

## Build

Visual Studio Developer Command Prompt:

```
cl /EHsc /std:c++14 /I include BankingSystem.cpp
```

g++ (MinGW on Windows, or any g++ install):

```
g++ -std=c++14 -I include BankingSystem.cpp -o BankingSystem
```

The code compiles cleanly with `g++ -std=c++14 -Wall`. The screen-clearing and pause commands (`system("cls")`, `system("pause>0")`) are Windows commands, so the intended environment is a Windows console.

## Data format

One record per line, fields separated by `#//#`:

```
Clients.txt : AccountNumber#//#PIN#//#Name#//#Phone#//#Balance
Users.txt   : Username#//#Password#//#PermissionMask
```

## Permission mask

Each permission is a power of two, and a user's mask is the bitwise OR of the permissions they hold. `-1` means full access.

| Permission | Value |
| --- | --- |
| List clients | 1 |
| Add clients | 2 |
| Delete clients | 4 |
| Update clients | 8 |
| Find clients | 16 |
| Manage transactions | 32 |
| Manage users | 64 |

Example: a mask of `3` (1 + 2) allows listing and adding clients only. A check is `(Permission & Mask) == Permission`.

## Repository structure

```
Banking-System/
├── BankingSystem.cpp       # application: data layer, logic, screens, menus
├── include/
│   ├── clsString.h         # reusable string utility class (used by the app)
│   └── clsDate.h           # reusable date class (standalone, not used by the app)
├── Clients.example.txt     # demo client data
├── Users.example.txt       # demo user data
├── LICENSE
└── README.md
```

## Design notes

The application itself is written in a procedural style: record `struct`s plus free functions grouped by role (load/save, authentication, transaction processing, display screens, menu handlers) inside one source file. The reusable, class-based parts are `clsString` (used by the app) and `clsDate` (a standalone date library that the app does not use). Splitting the application into classes and separate headers is the main planned improvement.

## Security and scope

This is an educational console project, not production banking software. Client PINs and user passwords are stored in plain-text files. It does not implement production-grade password hashing, encryption, database persistence, or transactional guarantees. Do not use real customer credentials or financial information.

## Author

Mahmoud EL-Sherif · [GitHub](https://github.com/Veloceon1)
