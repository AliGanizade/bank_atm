#include "accounts.h"
#include "storage.h"
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define INPUT_SIZE 256
static const char prompts[FIELD_COUNT][32] = {
    "ID (positive integer)", "First name", "Last name", "Type (checking/savings)",
    "Balance in AZN", "Branch", "Status (active/blocked)"
};
static int readLine(const char *prompt, char *line) {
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
static int choice(const char *prompt, int low, int high) {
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
static int inputField(Account *account, Field field) {
    char line[INPUT_SIZE];
    while (readLine(prompts[field], line)) {
        if (setField(account, field, line)) {
            return 1;
        }
        printf("Invalid %s. Try again.\n", fieldNames[field]);
    }
    return 0;
}
static void display(const Account *a) {
    printf("#%d | %s %s | %s | %d.%02d AZN | %s | %s\n", a->id, a->holder.first,
           a->holder.last, typeName(a->type), a->balance / 100, a->balance % 100,
           a->branch, statusName(a->status));
}
static void createAccount(AccountList *list) {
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
static void menu(AccountList *list) {
    while (1) {
        printf("\n1 Create   2 Count   0 Exit\n");
        int action = choice("Choice", 0, 2);
        if (action <= 0) {
            return;
        }
        if (action == 1) {
            createAccount(list);
        } else {
            printf("Total accounts: %d\n", list->count);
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
