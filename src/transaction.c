#include "transaction.h"
#include <stdio.h>
#include <unistd.h>

#define FRAUD_THRESHOLD 50000.0

static Account* find_acc(int id, Account** all, int count) {
    for (int i = 0; i < count; i++) {
        if (all[i]->id == id) return all[i];
    }
    return NULL;
}

void process_transaction(Transaction* trans, Account** all_accounts, int acc_count) {
    Account* from = find_acc(trans->from_id, all_accounts, acc_count);
    Account* to = find_acc(trans->to_id, all_accounts, acc_count);

    // Fraud Detection
    if (trans->amount > FRAUD_THRESHOLD) {
        printf("\n⚠️  [ALERT] Suspicious Transaction Detected: %.2f\n", trans->amount);
    }

    int success = 0;
    const char* msg = "";

    switch (trans->type) {
        case TYPE_DEPOSIT:
            if (to) {
                pthread_mutex_lock(&to->lock);
                to->balance += trans->amount;
                pthread_mutex_unlock(&to->lock);
                success = 1;
                msg = "Deposit success";
            }
            break;

        case TYPE_WITHDRAW:
            if (from) {
                pthread_mutex_lock(&from->lock);
                if (from->balance >= trans->amount) {
                    from->balance -= trans->amount;
                    success = 1;
                    msg = "Withdraw success";
                } else {
                    msg = "Insufficient funds";
                }
                pthread_mutex_unlock(&from->lock);
            }
            break;

        case TYPE_TRANSFER:
            if (from && to && from->id != to->id) {
                // Deadlock prevention
                Account *first, *second;
                if (from->id < to->id) {
                    first = from; second = to;
                } else {
                    first = to; second = from;
                }

                pthread_mutex_lock(&first->lock);
                pthread_mutex_lock(&second->lock);

                if (from->balance >= trans->amount) {
                    from->balance -= trans->amount;
                    to->balance += trans->amount;
                    success = 1;
                    msg = "Transfer success";
                } else {
                    msg = "Transfer failed: Insufficient funds";
                }

                pthread_mutex_unlock(&second->lock);
                pthread_mutex_unlock(&first->lock);
            }
            break;
    }

    if (success) {
        log_transaction(trans->from_id ? trans->from_id : trans->to_id, trans->type, trans->amount, STATUS_SUCCESS, msg);
        save_accounts(all_accounts, acc_count); // Persistence
    } else {
        if (trans->retry_count < 2) {
            trans->retry_count++;
            log_transaction(trans->from_id ? trans->from_id : trans->to_id, trans->type, trans->amount, STATUS_RETRYING, "Retrying...");
            usleep(100000); // Wait 100ms before retry
            process_transaction(trans, all_accounts, acc_count);
        } else {
            log_transaction(trans->from_id ? trans->from_id : trans->to_id, trans->type, trans->amount, STATUS_FAILED, msg);
        }
    }
}
