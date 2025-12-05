// C project that include all topics
//ATM simulator

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <assert.h>
#include <time.h>
#include <stdarg.h>
#include <stdint.h>  

#define ACCOUNTS_FILE "accounts.db"
#define TXN_LOG_FILE  "txns.log"
#define MAX_NAME_LEN  64
#define MAX_ACCOUNTS  1024
#define MINI_STMT_LEN 10


typedef enum { 
    TXN_DEPOSIT, 
    TXN_WITHDRAW, 
    TXN_TRANSFER_OUT, 
    TXN_TRANSFER_IN 
} TxnType;

typedef struct Transaction {
    TxnType type;
    double amount;
    time_t t;
    char note[128];
    struct Transaction *next;
} Transaction;

typedef struct {
    unsigned int acct_id;
    char name[MAX_NAME_LEN];
    int pin;
    double balance;
    time_t created;
    Transaction *mini_head;
    int mini_count;
} Account;


static Account *accounts = NULL;
static int account_count = 0;
static int accounts_capacity = 0;

void debug(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

/* --- HELPERS --- */

void current_timestr(time_t t, char *buf, size_t n) {
    struct tm *tmp = localtime(&t);  
    if (!tmp) {
        snprintf(buf, n, "UNKNOWN_TIME");
        return;
    }
    strftime(buf, n, "Y-m-%d H:M:%S", tmp);
}



void ensure_capacity(void) {
    if (accounts_capacity == 0) {
        accounts_capacity = 16;
        accounts = malloc(sizeof(Account) * accounts_capacity);
        assert(accounts);
    } else if (account_count >= accounts_capacity) {
        accounts_capacity *= 2;
        accounts = realloc(accounts, sizeof(Account) * accounts_capacity);
        assert(accounts);
    }
}

unsigned int gen_account_id(void) {
    unsigned int id;
    while (1) {
        id = 100000 + rand() % 900000;
        int unique = 1;
        for (int i = 0; i < account_count; i++) {
            if (accounts[i].acct_id == id) unique = 0;
        }
        if (unique) return id;
    }
}

Account *find_account(unsigned int id) {
    for (int i = 0; i < account_count; i++)
        if (accounts[i].acct_id == id) return &accounts[i];
    return NULL;
}

/* --- TRANSACTION MANAGEMENT --- */

void append_transaction(Account *acct, TxnType type, double amt, const char *fmt, ...) {
    assert(acct);

    Transaction *t = malloc(sizeof(Transaction));
    assert(t);

    t->type = type;
    t->amount = amt;
    t->t = time(NULL);

    va_list ap;
    va_start(ap, fmt);
    vsnprintf(t->note, sizeof(t->note), fmt, ap);
    va_end(ap);

    t->next = acct->mini_head;
    acct->mini_head = t;
    acct->mini_count++;

    /* Trim excess */
    if (acct->mini_count > MINI_STMT_LEN) {
        Transaction *cur = acct->mini_head;
        for (int i = 1; i < MINI_STMT_LEN; i++) cur = cur->next;
        Transaction *rem = cur->next;
        cur->next = NULL;
        while (rem) {
            Transaction *tmp = rem->next;
            free(rem);
            rem = tmp;
            acct->mini_count--;
        }
    }

    /* Append to log file */
    FILE *f = fopen(TXN_LOG_FILE, "a");
    if (f) {
        char tmstr[64];
        current_timestr(t->t, tmstr, sizeof(tmstr));
        const char *typeStr =
            (type == TXN_DEPOSIT ? "DEPOSIT" :
             type == TXN_WITHDRAW ? "WITHDRAW" :
             type == TXN_TRANSFER_OUT ? "TRANSFER_OUT" : "TRANSFER_IN");

        fprintf(f, "%s | acct:%u | %s | %.2f | %s\n",
            tmstr, acct->acct_id, typeStr, amt, t->note);
        fclose(f);
    }
}

void free_transactions(Account *acct) {
    Transaction *cur = acct->mini_head;
    while (cur) {
        Transaction *tmp = cur->next;
        free(cur);
        cur = tmp;
    }
    acct->mini_head = NULL;
}

/* --- FILE I/O --- */

int save_accounts(void) {
    FILE *f = fopen(ACCOUNTS_FILE, "wb");
    if (!f) return 0;

    fwrite(&account_count, sizeof(int), 1, f);
    for (int i = 0; i < account_count; i++) {
        Account *a = &accounts[i];

        fwrite(&a->acct_id, sizeof(unsigned int), 1, f);
        fwrite(a->name, 1, MAX_NAME_LEN, f);
        fwrite(&a->pin, sizeof(int), 1, f);
        fwrite(&a->balance, sizeof(double), 1, f);
        fwrite(&a->created, sizeof(time_t), 1, f);
    }

    fclose(f);
    return 1;
}

int load_accounts(void) {
    FILE *f = fopen(ACCOUNTS_FILE, "rb");
    if (!f) return 0;

    fread(&account_count, sizeof(int), 1, f);

    accounts_capacity = account_count * 2 + 4;
    accounts = malloc(sizeof(Account) * accounts_capacity);

    for (int i = 0; i < account_count; i++) {
        Account *a = &accounts[i];

        fread(&a->acct_id, sizeof(unsigned int), 1, f);
        fread(a->name, 1, MAX_NAME_LEN, f);
        fread(&a->pin, sizeof(int), 1, f);
        fread(&a->balance, sizeof(double), 1, f);
        fread(&a->created, sizeof(time_t), 1, f);

        a->mini_head = NULL;
        a->mini_count = 0;
    }

    fclose(f);
    return 1;
}

/* --- ACCOUNT OPERATIONS --- */

Account *create_account(const char *name, int pin, double deposit) {
    ensure_capacity();
    Account *a = &accounts[account_count];

    a->acct_id = gen_account_id();
    strncpy(a->name, name, MAX_NAME_LEN);
    a->pin = pin;
    a->balance = deposit;
    a->created = time(NULL);
    a->mini_head = NULL;
    a->mini_count = 0;

    if (deposit > 0)
        append_transaction(a, TXN_DEPOSIT, deposit, "Initial deposit");

    account_count++;
    save_accounts();

    return a;
}

Account *authenticate(unsigned int id, int pin) {
    Account *a = find_account(id);
    if (a && a->pin == pin) return a;
    return NULL;
}

int deposit(Account *a, double amt) {
    if (amt <= 0) return 0;
    a->balance += amt;
    append_transaction(a, TXN_DEPOSIT, amt, "Deposit");
    save_accounts();
    return 1;
}

int withdraw(Account *a, double amt) {
    if (amt <= 0 || a->balance < amt) return 0;
    a->balance -= amt;
    append_transaction(a, TXN_WITHDRAW, amt, "Withdrawal");
    save_accounts();
    return 1;
}

int transfer(Account *src, Account *dst, double amt) {
    if (amt <= 0 || src->balance < amt) return 0;
    src->balance -= amt;
    dst->balance += amt;

    append_transaction(src, TXN_TRANSFER_OUT, amt, "To %u", dst->acct_id);
    append_transaction(dst, TXN_TRANSFER_IN, amt, "From %u", src->acct_id);

    save_accounts();
    return 1;
}

int change_pin(Account *a, int old, int newp) {
    if (a->pin != old) return 0;
    a->pin = newp;
    save_accounts();
    return 1;
}

double apply_interest(Account *a, double rate, int months) {
    double monthly = rate / 100.0 / 12.0;
    double factor = pow(1 + monthly, months);
    double oldbal = a->balance;
    a->balance *= factor;
    double earned = a->balance - oldbal;
    append_transaction(a, TXN_DEPOSIT, earned, "Interest credit");
    save_accounts();
    return earned;
}

/* --- INPUT HELPERS --- */

void read_line(char *buf, int n) {
    fgets(buf, n, stdin);
    buf[strcspn(buf, "\n")] = 0;
}

int read_int(void) {
    char buf[32];
    read_line(buf, sizeof buf);
    return atoi(buf);
}

double read_double(void) {
    char buf[32];
    read_line(buf, sizeof buf);
    return atof(buf);
}

/* --- UI MENUS --- */

void print_account(Account *a) {
    printf("\nACCOUNT %u (%s)\nBalance: %.2f\n", a->acct_id, a->name, a->balance);
}

void mini_statement(Account *a) {
    printf("\nMini Statement:\n");
    Transaction *t = a->mini_head;
    while (t) {
        char tm[64];
        current_timestr(t->t, tm, sizeof tm);
        printf("%s | %.2f | %s\n", tm, t->amount, t->note);
        t = t->next;
    }
}

void user_menu(Account *a) {
    while (1) {
        printf("\n--- USER MENU ---\n");
        printf("1. Balance\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Transfer\n");
        printf("5. Mini-Statement\n");
        printf("6. Change PIN\n");
        printf("7. Interest\n");
        printf("8. Logout\n");
        printf("Choice: ");

        int c = read_int();

        if (c == 1) print_account(a);
        else if (c == 2) {
            printf("Amount: ");
            deposit(a, read_double());
        }
        else if (c == 3) {
            printf("Amount: ");
            withdraw(a, read_double());
        }
        else if (c == 4) {
            printf("Destination ID: ");
            unsigned int id = read_int();
            Account *d = find_account(id);
            if (!d) printf("Not found\n");
            else {
                printf("Amount: ");
                transfer(a, d, read_double());
            }
        }
        else if (c == 5) mini_statement(a);
        else if (c == 6) {
            printf("Old PIN: ");
            int old = read_int();
            printf("New PIN: ");
            int np = read_int();
            change_pin(a, old, np);
        }
        else if (c == 7) {
            printf("APR %%: ");
            double apr = read_double();
            printf("Months: ");
            int m = read_int();
            apply_interest(a, apr, m);
        }
        else if (c == 8) break;
    }
}

void main_menu(void) {
    while (1) {
        printf("\n=== ATM SIMULATOR ===\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Choice: ");

        int c = read_int();
        if (c == 1) {
            char name[64];
            printf("Name: ");
            read_line(name, sizeof name);
            printf("PIN: ");
            int pin = read_int();
            printf("Initial deposit: ");
            double dep = read_double();
            Account *a = create_account(name, pin, dep);
            printf("Account created! ID = %u\n", a->acct_id);
        }
        else if (c == 2) {
            printf("Account ID: ");
            unsigned int id = read_int();
            printf("PIN: ");
            int pin = read_int();
            Account *a = authenticate(id, pin);
            if (a) user_menu(a);
            else printf("Invalid login\n");
        }
        else if (c == 3) break;
    }
}

/* --- CLEANUP --- */
void free_all(void) {
    if (!accounts) return;
    for (int i = 0; i < account_count; i++)
        free_transactions(&accounts[i]);
    free(accounts);
}

/* --- MAIN ENTRY --- */
int main(void) {
    srand((unsigned)time(NULL) ^ (unsigned)(uintptr_t)&main);

    if (!load_accounts()) {
        accounts = NULL;
        account_count = 0;
        accounts_capacity = 0;
        printf("No database found. Starting fresh.\n");
    }

    main_menu();

    free_all();
    printf("Goodbye!\n");
    return 0;
}
