#include "storage.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#define DATA_FILE "accounts.txt"
#define TEMP_FILE "accounts.tmp"
#define BACKUP_FILE "accounts.bak"
static int parseRow(char *line, Account *a) {
    char part[512];
    int column = 0;
    int length = 0;
    for (int i = 0; ; i++) {
        char ch = line[i];
        if (ch == '|' || ch == '\n' || ch == '\0' || ch == '\r') {
            part[length] = '\0';
            if (column >= FIELD_COUNT || !setField(a, column, part)) {
                return 0;
            }
            column++;
            length = 0;
            if (ch != '|') {
                return column == FIELD_COUNT;
            }
        } else {
            part[length] = ch;
            length++;
        }
    }
}
int loadAccounts(AccountList *list) {
    //recover previous if write interrupted between renames
    FILE *file = fopen(DATA_FILE, "r");
    if (file == NULL && errno == ENOENT) {
        if (rename(BACKUP_FILE, DATA_FILE) == 0) {
            file = fopen(DATA_FILE, "r");
        }
    }
    if (file == NULL) {
        if (errno == ENOENT) {
            return 1;
        }
        perror(DATA_FILE);
        return 0;
    }
    char line[512];
    int ok = 1;
    while (fgets(line, sizeof line, file) != NULL) {
        Account a = {0};
        if (!parseRow(line, &a) || findAccount(list, a.id) >= 0) {
            fprintf(stderr, "Invalid or duplicate account on line %d.\n", list->count + 1);
            ok = 0;
            break;
        }
        if (!appendAccount(list, a)) {
            fprintf(stderr, "Out of memory.\n");
            ok = 0;
            break;
        }
    }
    if (ferror(file)) {
        perror(DATA_FILE);
        ok = 0;
    }
    fclose(file);
    return ok;
}
//finish writing replacement before go last saved file
int saveAccounts(const AccountList *list) {
    FILE *file = fopen(TEMP_FILE, "w");
    if (file == NULL) {
        perror(TEMP_FILE);
        return 0;
    }
    int ok = 1;
    for (int i = 0; i < list->count; i++) {
        const Account *a = &list->items[i];
        if (fprintf(file, "%d|%s|%s|%s|%d.%02d|%s|%s\n", a->id, a->holder.first,
                    a->holder.last, typeName(a->type), a->balance / 100,
                    a->balance % 100, a->branch, statusName(a->status)) < 0) {
            ok = 0;
            break;
        }
    }
    if (fclose(file) != 0) {
        ok = 0;
    }
    if (ok) {
        if (remove(BACKUP_FILE) != 0 && errno != ENOENT) {
            ok = 0;
        } else if (rename(DATA_FILE, BACKUP_FILE) != 0 && errno != ENOENT) {
            ok = 0;
        } else if (rename(TEMP_FILE, DATA_FILE) != 0) {
            rename(BACKUP_FILE, DATA_FILE);
            ok = 0;
        } else {
            remove(BACKUP_FILE);
        }
    }
    if (!ok) {
        remove(TEMP_FILE);
        fprintf(stderr, "Could not save accounts.txt.\n");
    }
    return ok;
}


