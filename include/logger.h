#ifndef LOGGER_H
#define LOGGER_H

#define TRANS_FILE "data/transactions.txt"

typedef enum {
    TYPE_DEPOSIT,
    TYPE_WITHDRAW,
    TYPE_TRANSFER
} TransType;

typedef enum {
    STATUS_SUCCESS,
    STATUS_FAILED,
    STATUS_RETRYING
} TransStatus;

void log_init();
void log_transaction(int acc_id, TransType type, double amount, TransStatus status, const char* message);
void log_destroy();

#endif // LOGGER_H
