#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

int totalBooks = 0;
int totalBorrowed = 0;
int totalReturned = 0;
int transactionID = 1000;

/* FILE HANDLING FUNCTIONS */
void loadData();
void saveData();

float applyBulkDiscount(int books);
float applyPatronDiscount(char status);
int calcFine(int damaged);
void borrowBooks(char status);
void returnBooks();
void addBook();
void removeBook();
void buyBooks(char status);
void viewRules();
void searchBook();

int main() {
    char userType;  
    char patronStatus;
    int membership;
    int choice;

    /* Load previous data from files */
    loadData();

    printf("Welcome to the Integrated Library Management System (ILMS)\n\n");

    printf("Are you a Patron or Administrator? (P = Patron, A = Admin): ");
    scanf(" %c", &userType);

    /* -------------------------
       ADMIN LOGIN WITH PASSWORD
       ------------------------- */
    if(userType == 'A' || userType == 'a') {
        char pass[20];
        printf("Enter admin password: ");
        scanf("%s", pass);

        if(strcmp(pass, "admin123") != 0) {
            printf("\nIncorrect password. Access denied.\n");
            return 0;
        }

        do {
            printf("\n===== Administrator Menu =====\n");
            printf("1. Add Books\n2. Remove Books\n3. View Total Books\n4. View Stats\n5. Search Book\n6. Exit\nEnter your choice: ");
            scanf("%d", &choice);

            switch(choice) {
                case 1: addBook(); break;
                case 2: removeBook(); break;
                case 3: printf("\nTotal Books in Library: %d\n", totalBooks); break;
                case 4: 
                    printf("\n--- Library Stats ---\n");
                    printf("Total Books Borrowed: %d\n", totalBorrowed);
                    printf("Total Books Returned: %d\n", totalReturned);
                    break;
                case 5: searchBook(); break;
                case 6: printf("Exiting Admin Menu...\n"); break;
                default: printf("\nInvalid choice. Try again.\n");
            }
        } while(choice != 6);

        /* Save on exit */
        saveData();
        return 0;
    }

    if(userType == 'P' || userType == 'p') {
        printf("Enter Patron Type (S = Student, A = Author, R = Regular): ");
        scanf(" %c", &patronStatus);

        printf("Do you have a membership card? (1 = Yes, 0 = No): ");
        scanf("%d", &membership);

        if(membership != 1) {
            printf("\nMembership card required to borrow books.\n");
            return 0;
        }

        do {
            printf("\n===== Patron Menu =====\n");
            printf("1. Borrow Books\n2. Return Books\n3. Buy Books\n4. View Borrowing Rules\n5. Exit\nEnter your choice: ");
            scanf("%d", &choice);

            switch(choice) {
                case 1: borrowBooks(patronStatus); break;
                case 2: returnBooks(); break;
                case 3: buyBooks(patronStatus); break;
                case 4: viewRules(); break;
                case 5: printf("\nThank you for using ILMS!\n"); break;
                default: printf("Invalid choice. Try again.\n");
            }
        } while(choice != 5);

        saveData();
    }

    return 0;
}

/* ---------------- FILE HANDLING ---------------- */

void loadData() {
    FILE *file;

    file = fopen("library.txt", "r");
    if(file != NULL) {
        fscanf(file, "%d", &totalBooks);
        fclose(file);
    }

    file = fopen("stats.txt", "r");
    if(file != NULL) {
        fscanf(file, "%d %d %d", &totalBorrowed, &totalReturned, &transactionID);
        fclose(file);
    }
}

void saveData() {
    FILE *file;

    file = fopen("library.txt", "w");
    fprintf(file, "%d", totalBooks);
    fclose(file);

    file = fopen("stats.txt", "w");
    fprintf(file, "%d %d %d", totalBorrowed, totalReturned, transactionID);
    fclose(file);
}

/* ------------------ ADD BOOK ------------------ */
void addBook() {
    int quantity;
    printf("\nHow many books would you like to add? ");
    scanf("%d", &quantity);

    if(quantity <= 0) {
        printf("Invalid number.\n");
        return;
    }

    if(totalBooks + quantity > MAX_BOOKS) {
        printf("Cannot add books. Library capacity exceeded!\n");
        return;
    }

    totalBooks += quantity;
    saveData();
    printf("%d books added. Total books: %d\n", quantity, totalBooks);
}

/* ------------------ REMOVE BOOK ------------------ */
void removeBook() {
    int quantity;
    char confirm;

    printf("\nHow many books would you like to remove? ");
    scanf("%d", &quantity);

    if(quantity <= 0) {
        printf("Invalid number.\n");
        return;
    }

    if(quantity > totalBooks) {
        printf("Cannot remove more books than available.\n");
        return;
    }

    printf("Are you sure you want to remove %d books? (y/n): ", quantity);
    scanf(" %c", &confirm);

    if(confirm != 'y') {
        printf("Operation cancelled.\n");
        return;
    }

    totalBooks -= quantity;
    saveData();
    printf("%d books removed. Remaining books: %d\n", quantity, totalBooks);
}

/* ------------------ SEARCH BOOK ------------------ */
void searchBook() {
    int id;
    printf("\nEnter Book ID to search (1 to %d): ", totalBooks);
    scanf("%d", &id);

    if(id >= 1 && id <= totalBooks)
        printf("Book with ID %d is AVAILABLE in the library.\n", id);
    else
        printf("Book Not Found.\n");
}

/* ------------------ BUY BOOKS ------------------ */
void buyBooks(char status) {
    int numBooks;
    float pricePerBook = 10.0;
    float totalPrice, bulkDiscount, patronDiscount, finalPrice;

    printf("\nEnter number of books to buy: ");
    scanf("%d", &numBooks);

    if(numBooks <= 0) {
        printf("Invalid number of books.\n");
        return;
    }

    totalPrice = numBooks * pricePerBook;

    bulkDiscount = applyBulkDiscount(numBooks);
    patronDiscount = applyPatronDiscount(status);

    finalPrice = totalPrice - bulkDiscount - patronDiscount;

    transactionID++;

    saveData();

    printf("\n--- Purchase Receipt ---\n");
    printf("Transaction ID: %d\n", transactionID);
    printf("Books Price: $%.2f\n", totalPrice);
    printf("Bulk Discount: $%.2f\n", bulkDiscount);
    printf("Patron Discount: $%.2f\n", patronDiscount);
    printf("Final Amount to Pay: $%.2f\n", finalPrice);
    printf("\nPurchase successful!\n");
}

float applyBulkDiscount(int books) {
    if(books == 3) return 10.0;
    if(books == 5) return 20.0;
    return 0;
}

float applyPatronDiscount(char status) {
    if(status == 'S' || status == 's') return 5.0;
    if(status == 'A' || status == 'a') return 7.0;
    return 0;
}

/* ------------------ BORROW BOOKS ------------------ */
void borrowBooks(char status) {
    int numBooks;
    printf("\nEnter number of books to borrow: ");
    scanf("%d", &numBooks);

    if(numBooks <= 0) {
        printf("Invalid number of books.\n");
        return;
    }

    int limit = 2;
    if(status == 'S' || status == 's') limit = 3;
    else if(status == 'A' || status == 'a') limit = 4;

    if(numBooks > limit) {
        printf("You cannot borrow more than %d books.\n", limit);
        return;
    }

    totalBorrowed++;
    saveData();

    printf("\nYou borrowed %d books successfully.\n", numBooks);
}

/* ------------------ RETURN BOOKS ------------------ */
void returnBooks() {
    int daysLate, damaged;

    printf("\nHow many days did you keep the books? ");
    scanf("%d", &daysLate);

    printf("Any book damaged? (1 = Yes, 0 = No): ");
    scanf("%d", &damaged);

    int fine = 0;
    if(daysLate > 15) fine += (daysLate - 15) * 2;
    fine += calcFine(damaged);

    totalReturned++;
    saveData();

    printf("\nTotal Fine: $%d\n", fine);
    printf("Books returned successfully!\n");
}

int calcFine(int damaged) {
    return (damaged == 1) ? 50 : 0;
}

/* ------------------ VIEW RULES ------------------ */
void viewRules() {
    printf("\n--- Borrowing Rules ---\n");
    printf("Students can borrow up to 3 books.\n");
    printf("Authors can borrow up to 4 books.\n");
    printf("Regular patrons can borrow up to 2 books.\n");
    printf("Late fee: $2 per day after 15 days.\n");
    printf("Damage fine: $50.\n");
}

