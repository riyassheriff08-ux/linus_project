#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <pthread.h>

#define MAX_NAME 50
#define ACCOUNTS_FILE "data/accounts.txt"

typedef struct {
    int id;
    char name[MAX_NAME];
    double balance;
    int pin;
    pthread_mutex_t lock;
} Account;

// Function prototypes
Account* create_account_obj(int id, const char* name, double balance, int pin);
void save_accounts(Account** accounts, int count);
int load_accounts(Account** accounts);
int authenticate(Account* account, int pin);
void destroy_account(Account* account);

#endif // ACCOUNT_H
