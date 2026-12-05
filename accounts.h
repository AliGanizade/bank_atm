#ifndef ACCOUNTS_H
#define ACCOUNTS_H
#include <stdbool.h>
#include <stddef.h>
typedef enum { CHECKING, SAVINGS } AccountType;
typedef enum { ACTIVE, BLOCKED } AccountStatus;
typedef struct {
    char first[48];
    char last[48];
} Name;
typedef struct {
    int id;
    Name holder;
    AccountType type;
    int balance; //in qepik
    char branch[64];
    AccountStatus status;
} Account;
typedef struct {
    Account *items;
    int count;
    int capacity;
} AccountList;
typedef enum { ID, FIRST, LAST, TYPE, BALANCE, BRANCH, STATUS, FIELD_COUNT } Field;
extern const char fieldNames[FIELD_COUNT][16];
int number(const char *text, int *value);
int setField(Account *account, Field field, const char *text);
int compareField(const Account *left, const Account *right, Field field);
int findAccount(AccountList *list, int id);
int appendAccount(AccountList *list, Account account);
void removeAccount(AccountList *list, int index);
void sortAccounts(AccountList *list, Field field);
const char *typeName(AccountType type);
const char *statusName(AccountStatus status);
#endif
