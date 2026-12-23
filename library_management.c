#include <stdio.h>
#include <string.h>

#define MAX 100

struct Book {
    int id;
    char title[50];
    char author[50];
    int issued;   /* 0 = available, 1 = issued */
};

struct Book lib[MAX];
int count = 0;

/* Returns -1 on invalid input */
int readInt(const char *msg) {
    char line[32];
    int n;
    printf("%s", msg);
    if (!fgets(line, sizeof line, stdin) || sscanf(line, "%d", &n) != 1)
        return -1;
    return n;
}

void readText(const char *msg, char *s, int size) {
    int c;
    printf("%s", msg);
    if (!fgets(s, size, stdin)) { s[0] = '\0'; return; }
    if (strchr(s, '\n'))
        s[strcspn(s, "\n")] = '\0';
    else
        while ((c = getchar()) != '\n' && c != EOF);  /* drop extra input */
}

int findBook(int id) {
    for (int i = 0; i < count; i++)
        if (lib[i].id == id) return i;
    return -1;
}

void printBook(struct Book b) {
    printf("%-6d %-25s %-20s %s\n", b.id, b.title, b.author,
           b.issued ? "Issued" : "Available");
}

void addBook(void) {
    if (count == MAX) { printf("Library is full.\n"); return; }
    struct Book b;
    b.id = readInt("Book ID: ");
    if (b.id <= 0 || findBook(b.id) != -1) {
        printf("Invalid or duplicate ID.\n");
        return;
    }
    readText("Title: ", b.title, sizeof b.title);
    readText("Author: ", b.author, sizeof b.author);
    b.issued = 0;
    lib[count++] = b;
    printf("Book added.\n");
}

void displayBooks(void) {
    if (count == 0) { printf("No books.\n"); return; }
    printf("%-6s %-25s %-20s %s\n", "ID", "Title", "Author", "Status");
    for (int i = 0; i < count; i++)
        printBook(lib[i]);
}

void searchBook(void) {
    int i = findBook(readInt("Book ID: "));
    if (i == -1) printf("Book not found.\n");
    else printBook(lib[i]);
}

/* status: 1 = issue, 0 = return */
void setIssued(int status) {
    int i = findBook(readInt("Book ID: "));
    if (i == -1) printf("Book not found.\n");
    else if (lib[i].issued == status)
        printf(status ? "Already issued.\n" : "Book was not issued.\n");
    else {
        lib[i].issued = status;
        printf(status ? "Book issued.\n" : "Book returned.\n");
    }
}

void deleteBook(void) {
    int i = findBook(readInt("Book ID: "));
    if (i == -1) { printf("Book not found.\n"); return; }
    for (; i < count - 1; i++)
        lib[i] = lib[i + 1];
    count--;
    printf("Book deleted.\n");
}

int main(void) {
    int choice;
    do {
        printf("\n--- Library Management ---\n"
               "1. Add  2. Display  3. Search  4. Issue\n"
               "5. Return  6. Delete  0. Exit\n");
        choice = readInt("Choice: ");
        if (feof(stdin)) break;
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: setIssued(1); break;
            case 5: setIssued(0); break;
            case 6: deleteBook(); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 0);
    return 0;
}
