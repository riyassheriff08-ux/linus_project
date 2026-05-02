#include "account.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

Account* create_account_obj(int id, const char* name, double balance, int pin) {
    Account* acc = (Account*)malloc(sizeof(Account));
    if (!acc) return NULL;
    acc->id = id;
    strncpy(acc->name, name, MAX_NAME);
    acc->balance = balance;
    acc->pin = pin;
    pthread_mutex_init(&acc->lock, NULL);
    return acc;
}

void save_accounts(Account** accounts, int count) {
    FILE* f = fopen(ACCOUNTS_FILE, "w");
    if (!f) {
        perror("Could not open accounts file for writing");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(f, "%d|%s|%.2f|%d\n", accounts[i]->id, accounts[i]->name, accounts[i]->balance, accounts[i]->pin);
    }
    fclose(f);
}

int load_accounts(Account** accounts) {
    FILE* f = fopen(ACCOUNTS_FILE, "r");
    if (!f) return 0;

    int count = 0;
    char line[200];
    while (fgets(line, sizeof(line), f)) {
        int id, pin;
        char name[MAX_NAME];
        double balance;
        if (sscanf(line, "%d|%[^|]|%lf|%d", &id, name, &balance, &pin) == 4) {
            accounts[count++] = create_account_obj(id, name, balance, pin);
        }
    }
    fclose(f);
    return count;
}

int authenticate(Account* account, int pin) {
    return account->pin == pin;
}

void destroy_account(Account* account) {
    if (account) {
        pthread_mutex_destroy(&account->lock);
        free(account);
    }
}
