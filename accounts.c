#include "accounts.h"
#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
const char fieldNames[FIELD_COUNT][16] = {
    "ID", "First name", "Last name", "Type", "Balance", "Branch", "Status"
};
const char *typeName(AccountType type) {
    if (type == CHECKING) {
        return "checking";
    }
    return "savings";
}
const char *statusName(AccountStatus status) {
    if (status == ACTIVE) {
        return "active";
    }
    return "blocked";
}
int number(const char *text, int *value) {
    int result = 0;
    if (text[0] == '\0') {
        return 0;
    }
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        int digit = text[i] - '0';
        if (result > (INT_MAX - digit) / 10) {
            return 0;
        }
        result = result * 10 + digit;
    }
    *value = result;
    return 1;
}
//azn directly in qepik keep comparisons
static int money(const char *text, int *value) {
    char whole[32];
    int i = 0;
    while (text[i] != '.' && text[i] != '\0') {
        if (i == 31) {
            return 0;
        }
        whole[i] = text[i];
        i++;
    }
    whole[i] = '\0';
    int units;
    int fraction = 0;
    if (!number(whole, &units)) {
        return 0;
    }
    if (text[i] == '.') {
        i++;
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        fraction = 10 * (text[i] - '0');
        i++;
        if (text[i] >= '0' && text[i] <= '9') {
            fraction += text[i] - '0';
            i++;
        }
        if (text[i] != '\0') {
            return 0;
        }
    }
    if (units > (INT_MAX - fraction) / 100) {
        return 0;
    }
    *value = units * 100 + fraction;
    return 1;
}
static int copyText(char *dest, size_t size, const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length >= size || text[0] == ' ' || text[length-1] == ' ') {
        return 0;
    }
    for (size_t i = 0; i < length; i++) {
        if (iscntrl((unsigned char)text[i]) || text[i] == '|') {
            return 0;
        }
    }
    strcpy(dest, text);
    return 1;
}
int setField(Account *a, Field field, const char *text) {
    int id;
    switch (field) {
        case ID:
            if (!number(text, &id) || id == 0) {
                return 0;
            }
            a->id = id;
            return 1;
        case FIRST: return copyText(a->holder.first, sizeof a->holder.first, text);
        case LAST: return copyText(a->holder.last, sizeof a->holder.last, text);
        case BRANCH: return copyText(a->branch, sizeof a->branch, text);
        case BALANCE: return money(text, &a->balance);
        case TYPE:
            if (strcmp(text, "checking") == 0) {
                a->type = CHECKING;
            } else if (strcmp(text, "savings") == 0) {
                a->type = SAVINGS;
            } else {
                return 0;
            }
            return 1;
        case STATUS:
            if (strcmp(text, "active") == 0) {
                a->status = ACTIVE;
            } else if (strcmp(text, "blocked") == 0) {
                a->status = BLOCKED;
            } else {
                return 0;
            }
            return 1;
        default: return 0;
    }
}
int findAccount(AccountList *list, int id) {
    for (int i = 0; i < list->count; i++) {
        if (list->items[i].id == id) {
            return i;
        }
    }
    return -1;
}
int appendAccount(AccountList *list, Account account) {
    if (list->count == list->capacity) {
        //double array when full, keep old pointer if allocation fails
        if (list->capacity > INT_MAX / (int)sizeof(Account) / 2) {
            return 0;
        }
        int next = 4;
        if (list->capacity > 0) {
            next = 2 * list->capacity;
        }
        Account *items = realloc(list->items, next * sizeof(Account));
        if (items == NULL) {
            return 0;
        }
        list->items = items;
        list->capacity = next;
    }
    list->items[list->count] = account;
    list->count++;
    return 1;
}
void removeAccount(AccountList *list, int index) {
    for (int i = index + 1; i < list->count; i++) {
        list->items[i - 1] = list->items[i];
    }
    list->count--;
}
//bubble sort swap neighbour acсs keeping 6 fields together
void sortAccounts(AccountList *list, Field field) {
    for (int end = list->count - 1; end > 0; end--) {
        for (int i = 0; i < end; i++) {
            if (compareField(&list->items[i], &list->items[i + 1], field) > 0) {
                Account temp = list->items[i];
                list->items[i] = list->items[i + 1];
                list->items[i + 1] = temp;
            }
        }
    }
}



