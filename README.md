# Concurrent Banking Transaction Processing System

A modular, industry-level banking transaction simulator written in C, demonstrating POSIX threads and synchronization mechanisms.

## Project Structure

- `include/`: Header files defining the system interfaces.
- `src/`: Implementation of account management, transactions, and banking logic.
- `Makefile`: Build script to compile the project.
- `bank_system`: The resulting executable.

## Features

- **Modular Design**: Separate components for Accounts, Transactions, Bank, and Logging.
- **Thread-Safety**: Uses `pthread_mutex_t` to protect shared data (account balances).
- **Deadlock Prevention**: Implements an ID-ordered locking strategy for transfers.
- **Thread-Safe Logging**: A global mutex ensures that console output from multiple threads is atomic and readable.
- **Scalable Simulation**: Easily adjust the number of threads and transactions.

## Synchronization Concepts Used

### 1. Mutex Locks
Each `Account` struct contains its own mutex. This allows concurrent operations on different accounts while ensuring that only one thread can modify a specific account's balance at a time.

### 2. Atomic Logging
A global mutex is used in `logger.c` to prevent "interleaved" output where lines from different threads get mixed together.

### 3. Deadlock Avoidance
When transferring money between two accounts, two locks must be held. To avoid the "circular wait" condition of deadlocks, the system always locks the account with the **smaller ID** first.

## Compilation and Execution

### Prerequisites
- GCC compiler
- Make utility
- POSIX-compliant environment (Linux, WSL, or macOS)

### Build
Run the following command in the project root:
```bash
make
```

### Run
Execute the binary:
```bash
./bank_system
```

### Clean
Remove build artifacts:
```bash
make clean
```

## Functional Requirements Covered
- [x] Account Management (ID, balance)
- [x] Transaction System (Deposit, Withdraw, Transfer)
- [x] Concurrency (Pthreads)
- [x] Synchronization (Mutexes, Deadlock avoidance)
- [x] Logging (Thread-safe, detailed)
- [x] Simulation (Random transactions, final report)
