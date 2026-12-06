# Banking System

A console-based C++ banking management project built around classes and separate screen headers.

## Features

- Client management: add, update, delete, search, and list clients.
- User management and access permissions.
- User login and login-register history.
- Deposits, withdrawals, and account-to-account transfers.
- Transfer history.
- ATM operations: quick withdrawal, normal withdrawal, deposit, and balance inquiry.
- ATM mini statement, failed-PIN lock tracking, and daily withdrawal limit handling.

## Technology and requirements

- C++17
- Microsoft Visual Studio / MSVC
- CMake 3.20 or newer (Visual Studio can open the repository folder as a CMake project)

The code uses MSVC-specific functionality and Windows console commands. A successful build has **not** been independently verified in this package environment.

## Build with Visual Studio

1. Install Visual Studio with the **Desktop development with C++** workload and CMake support.
2. Open this repository folder in Visual Studio (`File > Open > Folder`).
3. Select the `BankingSystem` CMake target and build.
4. Set the executable's working directory to a writable folder where the runtime data files are present.

## Runtime data files

The application reads and writes these files in its working directory:

- `Clients.txt`
- `Users.txt`
- `LoginRegister.txt`
- `TransferLog.txt`
- `ATMTransactions.txt`
- `ATMLockedAccounts.txt`

Example starter files are provided in `data/` with the `.example.txt` suffix. Copy the required examples into the application's working directory and remove the `.example` portion from each filename. The ATM files may start empty.

The included records are demonstration data, not real customer or banking records. Do not use real credentials or personal information.

## Project layout

```text
include/    Header files and application classes
src/        Application entry point
data/       Demonstration runtime-data examples
CMakeLists.txt
README.md
.gitignore
```

## Scope note

This is an educational console application, not production banking software. It has not been security-audited and must not be used to process real funds or customer data.
