#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "account.h"
#include "logger.h"

typedef struct {
    TransType type;
    int from_id;
    int to_id;
    double amount;
    int retry_count;
} Transaction;

// Function prototypes
void process_transaction(Transaction* trans, Account** all_accounts, int acc_count);

#endif // TRANSACTION_H
