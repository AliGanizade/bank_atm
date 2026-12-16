#include "accounts.h"
#include "storage.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INPUT_SIZE 256
const char prompts[FIELD_COUNT][32] = {
    "ID (positive integer)", "First name", "Last name", "Type (checking/savings)",
    "Balance in AZN", "Branch", "Status (active/blocked)"
};
int readLine(const char *prompt, char *line) {
    while (1) {
        printf("%s: ", prompt);
        fflush(stdout);
        if (fgets(line, INPUT_SIZE, stdin) == NULL) {
            return 0;
        }
        int n = 0;
        while (line[n] != '\0' && line[n] != '\r' && line[n] != '\n') {
            n++;
        }
        if (line[n] != '\0' || feof(stdin)) {
            line[n] = '\0';
            return 1;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        printf("Input too long. Try again.\n");
    }
}
int choice(const char *prompt, int low, int high) {
    char line[INPUT_SIZE];
    int value;
    while (readLine(prompt, line)) {
        if (number(line, &value) && value >= low && value <= high) {
            return value;
        }
        printf("Enter a number from %d to %d.\n", low, high);
    }
    return -1;
}
int inputField(Account *account, Field field) {
    char line[INPUT_SIZE];
    while (readLine(prompts[field], line)) {
        if (setField(account, field, line)) {
            return 1;
        }
        printf("Invalid %s. Try again.\n", fieldNames[field]);
    }
    return 0;
}
void display(const Account *a) {
    printf("#%d | %s %s | %s | %d.%02d AZN | %s | %s\n", a->id, a->holder.first,
           a->holder.last, typeName(a->type), a->balance / 100, a->balance % 100,
           a->branch, statusName(a->status));
}
int chooseField(Field first) {
    for (Field f = first; f < FIELD_COUNT; f++) {
        printf("%d. %s\n", (int)f + 1, fieldNames[f]);
    }
    int selection = choice("Field", first + 1, FIELD_COUNT);
    return selection - 1;
}
int selectAccount(AccountList *list) {
    int id = choice("Account ID", 1, INT_MAX);
    int index = findAccount(list, id);
    if (index == -1 && id != -1) {
        printf("Account not found.\n");
    }
    return index;
}
void createAccount(AccountList *list) {
    Account a = {0};
    if (!inputField(&a, ID)) {
        return;
    }
    if (findAccount(list, a.id) >= 0) {
        printf("This ID already exists.\n");
        return;
    }
    for (Field f = FIRST; f < FIELD_COUNT; f++) {
        if (!inputField(&a, f)) {
            return;
        }
    }
    if (!appendAccount(list, a)) {
        printf("Out of memory.\n");
        return;
    }
    if (saveAccounts(list)) {
        printf("Account created.\n");
    } else {
        list->count--;
    }
}
void editAccount(AccountList *list, Account *a) {
    display(a);
    int field = chooseField(FIRST);
    Account original = *a;
    if (field < 0 || !inputField(a, (Field)field)) {
        return;
    }
    if (saveAccounts(list)) {
        printf("Account updated.\n");
    } else {
        *a = original;
    }
}
void deleteAccount(AccountList *list, int index) {
    Account *a = &list->items[index];
    display(a);
    if (choice("Delete this account? 1 yes, 0 cancel", 0, 1) != 1) {
        return;
    }
    Account original = *a;
    removeAccount(list, index);
    if (saveAccounts(list)) {
        printf("Account deleted.\n");
    } else {
        for (int i = list->count; i > index; i--) {
            list->items[i] = list->items[i - 1];
        }
        *a = original;
        list->count++;
    }
}
typedef enum { EQUAL, LESS, GREATER, AT_MOST, AT_LEAST } Relation;
typedef struct {
    Account values;
    int selected[FIELD_COUNT];
    Relation balanceRule;
} Filter;
int matches(const Account *a, const Filter *filter) {
    for (Field f = ID; f < FIELD_COUNT; f++) {
        if (!filter->selected[f]) {
            continue;
        }
        int difference = compareField(a, &filter->values, f);
        if (f != BALANCE || filter->balanceRule == EQUAL) {
            if (difference != 0) {
                return 0;
            }
        } else if (filter->balanceRule == LESS && difference >= 0) {
            return 0;
        } else if (filter->balanceRule == GREATER && difference <= 0) {
            return 0;
        } else if (filter->balanceRule == AT_MOST && difference > 0) {
            return 0;
        } else if (filter->balanceRule == AT_LEAST && difference < 0) {
            return 0;
        }
    }
    return 1;
}
void searchAccounts(AccountList *list) {
    Filter filter = {0};
    char line[INPUT_SIZE];
    printf("Press Enter to skip any field. Blank filters show all accounts.\n");
    for (Field f = ID; f < FIELD_COUNT; f++) {
        while (1) {
            if (!readLine(prompts[f], line)) {
                return;
            }
            if (*line == '\0') {
                break;
            }
            if (setField(&filter.values, f, line)) {
                filter.selected[f] = 1;
                break;
            }
            printf("Invalid %s. Try again.\n", fieldNames[f]);
        }
        if (f == BALANCE && filter.selected[f]) {
            int rule = choice("Balance comparison (0 =, 1 <, 2 >, 3 <=, 4 >=)", 0, 4);
            if (rule < 0) {
                return;
            }
            filter.balanceRule = (Relation)rule;
        }
    }
    int found = 0;
    for (int i = 0; i < list->count; i++) {
        if (matches(&list->items[i], &filter)) {
            display(&list->items[i]);
            found++;
        }
    }
    printf("Matches: %d\n", found);
    if (found == 0) {
        return;
    }
    int action = choice("0 Back, 1 Edit a result, 2 Delete a result", 0, 2);
    if (action <= 0) {
        return;
    }
    int index = selectAccount(list);
    if (index == -1) {
        return;
    }
    Account *a = &list->items[index];
    if (!matches(a, &filter)) {
        printf("That ID is outside the search results.\n");
    } else if (action == 1) {
        editAccount(list, a);
    } else {
        deleteAccount(list, index);
    }
}
void transaction(AccountList *list, int withdraw) {
    int index = selectAccount(list);
    if (index == -1) {
        return;
    }
    Account *a = &list->items[index];
    if (a->status == BLOCKED) {
        printf("Account is blocked.\n");
        return;
    }
    Account amount = {0};
    char line[INPUT_SIZE];
    if (!readLine("Amount in AZN", line)) {
        return;
    }
    if (!setField(&amount, BALANCE, line) || amount.balance == 0) {
        printf("Enter a positive amount with at most two decimal places.\n");
        return;
    }
    if (withdraw && amount.balance > a->balance) {
        printf("Insufficient funds.\n");
        return;
    }
    if (!withdraw && amount.balance > INT_MAX - a->balance) {
        printf("Balance limit exceeded.\n");
        return;
    }
    int previous = a->balance;
    if (withdraw) {
        a->balance -= amount.balance;
    } else {
        a->balance += amount.balance;
    }
    if (saveAccounts(list)) {
        display(a);
    } else {
        a->balance = previous;
    }
}
void menu(AccountList *list) {
    while (!feof(stdin) && !ferror(stdin)) {
        printf("\n--- Bank ATM ---\n1 Create     2 Search     3 Edit     4 Delete\n"
               "5 Sort       6 Count      7 Deposit  8 Withdraw     0 Exit\n");
        int action = choice("Choice", 0, 8);
        if (action <= 0) {
            return;
        }
        if (action == 1) {
            createAccount(list);
        } else if (action == 2) {
            searchAccounts(list);
        } else if (action == 3 || action == 4) {
            int index = selectAccount(list);
            if (index >= 0) {
                Account *a = &list->items[index];
                if (action == 3) {
                    editAccount(list, a);
                } else {
                    deleteAccount(list, index);
                }
            }
        } else if (action == 5) {
            int field = chooseField(ID);
            if (field >= 0) {
                sortAccounts(list, (Field)field);
                for (int i = 0; i < list->count; i++) {
                    display(&list->items[i]);
                }
            }
        } else if (action == 6) {
            printf("Total accounts: %d\n", list->count);
        } else {
            transaction(list, action == 8);
        }
    }
}
int main(int argc, char *argv[]) {
    AccountList list = {0};
    int result = 0;
    if (!loadAccounts(&list)) {
        result = 1;
    } else if (argc == 1) {
        menu(&list);
    } else if (argc == 2 && strcmp(argv[1], "count") == 0) {
        printf("Total accounts: %d\n", list.count);
    } else if (argc == 3 && strcmp(argv[1], "find") == 0) {
        int id;
        if (!number(argv[2], &id) || id == 0) {
            fprintf(stderr, "ID must be a positive integer.\n");
            result = 1;
        } else {
            int index = findAccount(&list, id);
            if (index == -1) {
                fprintf(stderr, "Account not found.\n");
                result = 1;
            } else {
                display(&list.items[index]);
            }
        }
    } else {
        fprintf(stderr, "Usage: %s [count | find ID]\n", argv[0]);
        result = 1;
    }
    free(list.items);
    return result;
}
