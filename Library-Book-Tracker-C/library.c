// Library Book Tracker
// Language: C
// Concepts: Structures, Arrays, File I/O, Menu-driven program
// Author: Tishya Patel | B.E. CSE | NLJIET

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define FILENAME "books.dat"

// ── Structure ─────────────────────────────────────────────────
typedef struct {
    int id;
    char title[100];
    char author[60];
    int year;
    int available; // 1 = available, 0 = issued
} Book;

// ── Global data ───────────────────────────────────────────────
Book library[MAX_BOOKS];
int bookCount = 0;

// ── File Operations ───────────────────────────────────────────
void saveToFile() {
    FILE *fp = fopen(FILENAME, "wb");
    if (!fp) { printf("Error saving data.\n"); return; }
    fwrite(&bookCount, sizeof(int), 1, fp);
    fwrite(library, sizeof(Book), bookCount, fp);
    fclose(fp);
}

void loadFromFile() {
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) return; // no file yet, fresh start
    fread(&bookCount, sizeof(int), 1, fp);
    fread(library, sizeof(Book), bookCount, fp);
    fclose(fp);
}

// ── Helpers ───────────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void printLine() {
    printf("--------------------------------------------------\n");
}

void printHeader() {
    printLine();
    printf("        📚 LIBRARY BOOK TRACKER SYSTEM\n");
    printLine();
}

int generateID() {
    if (bookCount == 0) return 1001;
    return library[bookCount - 1].id + 1;
}

// ── 1. Add Book ───────────────────────────────────────────────
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book b;
    b.id = generateID();
    b.available = 1;

    printf("\nEnter Book Title  : ");
    getchar(); // flush buffer
    fgets(b.title, sizeof(b.title), stdin);
    b.title[strcspn(b.title, "\n")] = 0;

    printf("Enter Author Name : ");
    fgets(b.author, sizeof(b.author), stdin);
    b.author[strcspn(b.author, "\n")] = 0;

    printf("Enter Publish Year: ");
    scanf("%d", &b.year);

    library[bookCount++] = b;
    saveToFile();

    printf("\n✅ Book added successfully! Book ID: %d\n", b.id);
}

// ── 2. Display All Books ──────────────────────────────────────
void displayBooks() {
    if (bookCount == 0) {
        printf("\nNo books in the library yet.\n");
        return;
    }

    printf("\n%-6s %-35s %-25s %-6s %-10s\n",
           "ID", "Title", "Author", "Year", "Status");
    printLine();

    for (int i = 0; i < bookCount; i++) {
        printf("%-6d %-35s %-25s %-6d %-10s\n",
               library[i].id,
               library[i].title,
               library[i].author,
               library[i].year,
               library[i].available ? "Available" : "Issued");
    }
    printf("\nTotal books: %d\n", bookCount);
}

// ── 3. Search Book ────────────────────────────────────────────
void searchBook() {
    int choice;
    printf("\n1. Search by ID\n2. Search by Title\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int id;
        printf("Enter Book ID: ");
        scanf("%d", &id);
        for (int i = 0; i < bookCount; i++) {
            if (library[i].id == id) {
                printf("\n📖 Book Found:\n");
                printf("   ID     : %d\n", library[i].id);
                printf("   Title  : %s\n", library[i].title);
                printf("   Author : %s\n", library[i].author);
                printf("   Year   : %d\n", library[i].year);
                printf("   Status : %s\n", library[i].available ? "Available" : "Issued");
                return;
            }
        }
        printf("Book with ID %d not found.\n", id);

    } else if (choice == 2) {
        char keyword[100];
        printf("Enter Title keyword: ");
        getchar();
        fgets(keyword, sizeof(keyword), stdin);
        keyword[strcspn(keyword, "\n")] = 0;

        int found = 0;
        for (int i = 0; i < bookCount; i++) {
            if (strstr(library[i].title, keyword) != NULL) {
                printf("\n📖 ID: %d | %s | %s | %d | %s\n",
                       library[i].id, library[i].title,
                       library[i].author, library[i].year,
                       library[i].available ? "Available" : "Issued");
                found = 1;
            }
        }
        if (!found) printf("No books found matching \"%s\".\n", keyword);
    }
}

// ── 4. Delete Book ────────────────────────────────────────────
void deleteBook() {
    int id;
    printf("\nEnter Book ID to delete: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (library[i].id == id) {
            // shift left
            for (int j = i; j < bookCount - 1; j++)
                library[j] = library[j + 1];
            bookCount--;
            saveToFile();
            printf("✅ Book deleted successfully.\n");
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

// ── 5. Issue / Return Book ────────────────────────────────────
void issueReturn() {
    int choice, id;
    printf("\n1. Issue Book\n2. Return Book\nEnter choice: ");
    scanf("%d", &choice);
    printf("Enter Book ID: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (library[i].id == id) {
            if (choice == 1) {
                if (!library[i].available) {
                    printf("Book is already issued.\n");
                } else {
                    library[i].available = 0;
                    saveToFile();
                    printf("✅ Book issued successfully.\n");
                }
            } else {
                if (library[i].available) {
                    printf("Book is already available.\n");
                } else {
                    library[i].available = 1;
                    saveToFile();
                    printf("✅ Book returned successfully.\n");
                }
            }
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

// ── 6. Count Summary ─────────────────────────────────────────
void showSummary() {
    int available = 0, issued = 0;
    for (int i = 0; i < bookCount; i++) {
        if (library[i].available) available++;
        else issued++;
    }
    printf("\n📊 Library Summary:\n");
    printf("   Total Books : %d\n", bookCount);
    printf("   Available   : %d\n", available);
    printf("   Issued      : %d\n", issued);
}

// ── Main Menu ─────────────────────────────────────────────────
int main() {
    loadFromFile();

    int choice;
    do {
        clearScreen();
        printHeader();
        printf("  1. Add Book\n");
        printf("  2. Display All Books\n");
        printf("  3. Search Book\n");
        printf("  4. Delete Book\n");
        printf("  5. Issue / Return Book\n");
        printf("  6. Library Summary\n");
        printf("  0. Exit\n");
        printLine();
        printf("  Enter choice: ");
        scanf("%d", &choice);
        printf("\n");

        switch (choice) {
            case 1: addBook();      break;
            case 2: displayBooks(); break;
            case 3: searchBook();   break;
            case 4: deleteBook();   break;
            case 5: issueReturn();  break;
            case 6: showSummary();  break;
            case 0: printf("Goodbye! 👋\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }

        if (choice != 0) {
            printf("\nPress Enter to continue...");
            getchar(); getchar();
        }

    } while (choice != 0);

    return 0;
}
