#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>
#include "account.h"
#include "transaction.h"
#include "queue.h"
#include "logger.h"

#define MAX_SYSTEM_ACCOUNTS 100
#define NUM_WORKERS 3

Account* all_accounts[MAX_SYSTEM_ACCOUNTS];
int account_count = 0;
TransactionQueue trans_queue;
int system_running = 1;

void* worker_thread(void* arg) {
    (void)arg; // Suppress unused parameter warning
    while (system_running) {
        Transaction trans = dequeue(&trans_queue);
        if (!system_running) break; // Exit if system shutting down
        process_transaction(&trans, all_accounts, account_count);
    }
    return NULL;
}

void show_menu() {
    printf("\n====================================");
    printf("\n   CONCURRENT BANKING SYSTEM");
    printf("\n====================================");
    printf("\n1. Create Account");
    printf("\n2. Login & Transact");
    printf("\n3. Exit");
    printf("\nSelection: ");
}

void handle_transaction(Account* user_acc) {
    int choice;
    printf("\n--- Account: %s (ID: %d) ---", user_acc->name, user_acc->id);
    printf("\n1. Deposit");
    printf("\n2. Withdraw");
    printf("\n3. Transfer");
    printf("\n4. View Balance");
    printf("\nSelection: ");
    scanf("%d", &choice);

    Transaction trans;
    trans.retry_count = 0;
    trans.from_id = user_acc->id;
    trans.to_id = 0;

    switch (choice) {
        case 1:
            trans.type = TYPE_DEPOSIT;
            trans.from_id = 0;
            trans.to_id = user_acc->id;
            printf("Enter amount: ");
            scanf("%lf", &trans.amount);
            enqueue(&trans_queue, trans);
            printf("Transaction queued successfully.");
            break;
        case 2:
            trans.type = TYPE_WITHDRAW;
            printf("Enter amount: ");
            scanf("%lf", &trans.amount);
            enqueue(&trans_queue, trans);
            printf("Transaction queued successfully.");
            break;
        case 3:
            trans.type = TYPE_TRANSFER;
            printf("Enter target Account ID: ");
            scanf("%d", &trans.to_id);
            printf("Enter amount: ");
            scanf("%lf", &trans.amount);
            enqueue(&trans_queue, trans);
            printf("Transaction queued successfully.");
            break;
        case 4:
            pthread_mutex_lock(&user_acc->lock);
            printf("Current Balance: %.2f", user_acc->balance);
            pthread_mutex_unlock(&user_acc->lock);
            break;
    }
}

int main() {
    log_init();
    queue_init(&trans_queue);
    account_count = load_accounts(all_accounts);

    pthread_t workers[NUM_WORKERS];
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&workers[i], NULL, worker_thread, NULL);
    }

    int choice;
    while (1) {
        show_menu();
        if (scanf("%d", &choice) != 1) break;

        if (choice == 1) {
            char name[MAX_NAME];
            int pin;
            double initial;
            printf("Enter Name: ");
            scanf("%s", name);
            printf("Enter 4-digit PIN: ");
            scanf("%d", &pin);
            printf("Initial Deposit: ");
            scanf("%lf", &initial);

            all_accounts[account_count] = create_account_obj(account_count + 1, name, initial, pin);
            account_count++;
            save_accounts(all_accounts, account_count);
            printf("Account created! Your ID is: %d", account_count);
        } else if (choice == 2) {
            int id, pin;
            printf("Enter Account ID: ");
            scanf("%d", &id);
            printf("Enter PIN: ");
            scanf("%d", &pin);

            Account* found = NULL;
            for(int i=0; i<account_count; i++) {
                if(all_accounts[i]->id == id) {
                    found = all_accounts[i];
                    break;
                }
            }

            if (found && authenticate(found, pin)) {
                handle_transaction(found);
            } else {
                printf("Invalid ID or PIN!");
            }
        } else if (choice == 3) {
            system_running = 0;
            // Set queue shutdown flag and wake up worker threads
            pthread_mutex_lock(&trans_queue.lock);
            trans_queue.is_shutdown = 1;
            pthread_cond_broadcast(&trans_queue.cond_not_empty); 
            pthread_mutex_unlock(&trans_queue.lock);
            break;
        }
    }

    // Print Final Summary Report
    printf("\n\n====================================");
    printf("\n      FINAL BANKING SUMMARY");
    printf("\n====================================");
    for (int i = 0; i < account_count; i++) {
        pthread_mutex_lock(&all_accounts[i]->lock);
        printf("\nID: %03d | Name: %-15s | Balance: %10.2f", 
               all_accounts[i]->id, all_accounts[i]->name, all_accounts[i]->balance);
        pthread_mutex_unlock(&all_accounts[i]->lock);
    }
    printf("\n====================================");
    printf("\nAudit logs saved to: data/transactions.txt");
    printf("\nAccount data saved to: data/accounts.txt");
    printf("\n====================================\n");

    // Cleanup
    printf("\nShutting down system...\n");
    
    // Wait for all worker threads to finish
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }

    log_destroy();
    queue_destroy(&trans_queue);
    for (int i = 0; i < account_count; i++) {
        destroy_account(all_accounts[i]);
    }

    return 0;
}
