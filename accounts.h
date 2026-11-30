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

#endif
