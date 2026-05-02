#include "logger.h"
#include <stdio.h>
#include <time.h>
#include <pthread.h>

static pthread_mutex_t log_lock;

void log_init() {
    pthread_mutex_init(&log_lock, NULL);
}

void log_transaction(int acc_id, TransType type, double amount, TransStatus status, const char* message) {
    pthread_mutex_lock(&log_lock);
    
    FILE* f = fopen(TRANS_FILE, "a");
    if (!f) {
        pthread_mutex_unlock(&log_lock);
        return;
    }

    time_t now;
    time(&now);
    char* t_str = ctime(&now);
    t_str[24] = '\0'; // Remove newline

    const char* type_str[] = {"DEPOSIT", "WITHDRAW", "TRANSFER"};
    const char* stat_str[] = {"SUCCESS", "FAILED", "RETRYING"};

    fprintf(f, "[%s] Acc:%d | Type:%s | Amt:%.2f | Stat:%s | Msg:%s\n", 
            t_str, acc_id, type_str[type], amount, stat_str[status], message);
    
    // Also print to console for CLI feedback
    printf("\n>>> [LOG] Acc:%d | %s | %.2f | %s\n", acc_id, type_str[type], amount, stat_str[status]);
    
    fclose(f);
    pthread_mutex_unlock(&log_lock);
}

void log_destroy() {
    pthread_mutex_destroy(&log_lock);
}
