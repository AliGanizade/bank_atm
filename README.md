Bank ATM
Сommand line program written in C that manages bank accounts and simulates deposits and withdrawals in AZN and saves accounts to a text file so they can be opened again after the program closes.

Build and run 
I built and launched program on Windows using Microsoft C compiler included with Visual Studio.
Open Developer PowerShell for Visual Studio
Go to the project folder containing main.c, accounts.c, and storage.c
Compile project and start the program

cl /nologo /std:c11 /W4 /D_CRT_SECURE_NO_WARNINGS main.c accounts.c storage.c /Fe:atm.exe
.\atm.exe

After the first build, you can open regular PowerShell in the same folder and run .\atm.exe. Rebuild executable after editing .c or .h file.

Using ATM
Enter a number at choice prompt.

1) Create - Add account with unique positive ID
2) Search - Find accounts using one or more filters, can edit or delete matching account from results
3) Edit - Select account by ID and update one of its fields, ID stays fixed
4) Delete - Select account by ID, review its details, confirm deletion
5) Sort - Display accounts in ascending order by any of seven searchable fields
6) Count - Show the total number of accounts
7) Deposit - Add money to active account
8) Withdraw - Withdraw money from active account if balance is sufficient
0) Exit - Close program

Create your first account
Choose 1 and enter following values, press Enter after each one.
Example:
ID 101
First name Ali
Last name Ganizade 
Type checking
Balance in AZN 500.50
Branch Baku
Status active

For account type, enter checking or savings. For status, enter active or blocked, both accept lowercase words, enter amounts using decimal point and up to 2 decimal places

Search with multiple filters
Choose 2 to search, press Enter to skip field, account appears in the results only if it matches every condition you entered, leaving all fields blank displays all accounts, text searches are exact and case sensitive.
Example:
1) Skip ID, enter (Name) for first name, and skip last name and type
2) Enter 500 for balance, at comparison prompt, choose 2 for greater than
3) Enter (Branch name) for branch and skip status

Account with exactly 500.00 AZN is excluded, with 650.00 AZN appears if the first name and branch also match.

Command-line operations
You can count accounts or find one by ID directly from PowerShell, run these commands from the same folder where you created the accounts
.\atm.exe count
.\atm.exe find 101

Account structure
Each Account has 6 attributes
id - Unique positive account number
holder - Name structure containing first and last name
type - Account type, stored as an AccountType enum
balance - Amount stored as integer in qəpik and displayed in AZN
branch - Bank branch name 
status - Account status stored as AccountStatus enum

Name counts as 1 account attribute, first and last name can be searched and sorted independently, giving seven searchable and sortable fields in total.

Project files
main.c  -Interactive menu, input handling, combined filters, ATM transactions, and command line arguments
accounts.h - Account structures, enumerations, and account function declarations
accounts.c - Field validation, ID lookup, dynamic array management, removal, and sorting
storage.h - Declarations for loading and saving accounts
storage.c - Reads account records from disk and writes updates
.gitignore - Keeps executable and local account data out of repository

Data storage
While program runs, AccountList holds pointer to a dynamically allocated array of accounts, array grows with realloc when it reaches capacity, program releases memory before exiting. After successful change, program saves records to accounts.txt in current working directory. It writes new data to accounts.tmp before replacing previous file, to reopen the same accounts later, launch program from the same directory.
