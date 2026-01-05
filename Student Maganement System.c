/**
 * ============================================================================
 * Project: Secure Student Management System (Binary Implementation)
 * Author:  Modern C Developer
 * File:    main.c
 *
 * SECURITY EXPLANATION:
 * This program uses 'Binary Serialization'. Instead of writing text (ASCII),
 * we write the raw memory bytes of the struct directly to the disk.
 *
 * 1. Why it is unreadable: An integer `12345` is stored as 4 bytes (e.g., 0x39 0x30 0x00 0x00).
 *    Text editors try to interpret these bytes as characters. 0x00 is NULL,
 *    which often breaks text editors or shows up as squares/garbage.
 * 2. Why it is uneditable: If a user opens the file in Notepad and adds a space,
 *    it shifts the byte alignment. The C program expects chunks of exactly
 *    `sizeof(Student)`. One extra byte corrupts the entire read sequence.
 * ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h> // For getch() (Windows). Use curses.h on Linux/Mac if needed.

// --- Configuration & Macros ---
#define DATA_FILE "students.dat"
#define TEMP_FILE "temp.dat"
#define CSV_EXPORT "report.csv"
#define ADMIN_PASS "admin123"

// ANSI Colors for Modern UI
#define COL_RED     "\033[1;31m"
#define COL_GREEN   "\033[1;32m"
#define COL_YELLOW  "\033[1;33m"
#define COL_BLUE    "\033[1;34m"
#define COL_CYAN    "\033[1;36m"
#define COL_RESET   "\033[0m"

// --- Data Structures ---
typedef struct {
    int id;
    char name[50];
    char course[30];
    char email[50];
    float gpa;
} Student;

// --- Function Prototypes ---
void addStudent();
void viewAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void showStatistics();
void exportToCSV();
int  login();
int  checkIdExists(int id);
void printHeader(const char* title);
void clearInputBuffer();
void pauseSystem();

// --- Main Driver ---
int main() {
    int choice;

    // 1. Security Check
    if (!login()) {
        printf(COL_RED "\n[!] Access Denied. System Terminating.\n" COL_RESET);
        return 1;
    }

    // 2. Main Menu Loop
    while (1) {
        printHeader("ADMIN DASHBOARD");
        printf(COL_CYAN " 1." COL_RESET " Add New Student\n");
        printf(COL_CYAN " 2." COL_RESET " View All Records\n");
        printf(COL_CYAN " 3." COL_RESET " Search by ID\n");
        printf(COL_CYAN " 4." COL_RESET " Update Info " COL_YELLOW "(Direct File Access)" COL_RESET "\n");
        printf(COL_CYAN " 5." COL_RESET " Delete Record\n");
        printf(COL_CYAN " 6." COL_RESET " Class Statistics\n");
        printf(COL_CYAN " 7." COL_RESET " Export Data to CSV\n");
        printf(COL_CYAN " 0." COL_RESET " Exit\n");
        printf("--------------------------------------------------\n");
        printf("Enter Choice: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: showStatistics(); break;
            case 7: exportToCSV(); break;
            case 0:
                printf(COL_GREEN "\nSaving data securely... Goodbye!\n" COL_RESET);
                exit(0);
            default:
                printf(COL_RED "Invalid Option.\n" COL_RESET);
                pauseSystem();
        }
    }
    return 0;
}

// --- Core Function Implementations ---

// 1. CREATE: Writes raw bytes using fwrite
void addStudent() {
    printHeader("ADD NEW STUDENT");
    FILE *fp = fopen(DATA_FILE, "ab"); // "ab" = Append Binary

    if (!fp) {
        printf(COL_RED "Error opening file.\n" COL_RESET);
        return;
    }

    Student s;
    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    clearInputBuffer();

    if (checkIdExists(s.id)) {
        printf(COL_RED "Error: ID %d already exists!\n" COL_RESET, s.id);
        fclose(fp);
        pauseSystem();
        return;
    }

    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; // Strip newline

    printf("Enter Course: ");
    fgets(s.course, sizeof(s.course), stdin);
    s.course[strcspn(s.course, "\n")] = 0;

    printf("Enter Email: ");
    fgets(s.email, sizeof(s.email), stdin);
    s.email[strcspn(s.email, "\n")] = 0;

    printf("Enter GPA (0.0 - 4.0): ");
    scanf("%f", &s.gpa);

    // SECURITY: Writing the struct directly to binary file
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);

    printf(COL_GREEN "\n[+] Student added securely.\n" COL_RESET);
    pauseSystem();
}

// 2. READ: Reads raw bytes using fread
void viewAllStudents() {
    printHeader("ALL STUDENTS");
    FILE *fp = fopen(DATA_FILE, "rb"); // "rb" = Read Binary

    if (!fp) {
        printf(COL_YELLOW "No records found (File missing).\n" COL_RESET);
        pauseSystem();
        return;
    }

    Student s;
    printf(COL_BLUE "%-6s %-20s %-15s %-25s %-5s\n" COL_RESET, "ID", "NAME", "COURSE", "EMAIL", "GPA");
    printf("--------------------------------------------------------------------------------\n");

    // Loop through binary file one struct size at a time
    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("%-6d %-20s %-15s %-25s %-5.2f\n", s.id, s.name, s.course, s.email, s.gpa);
    }

    fclose(fp);
    pauseSystem();
}

// 3. SEARCH
void searchStudent() {
    printHeader("SEARCH DATABASE");
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return;

    int targetId;
    int found = 0;
    Student s;

    printf("Enter ID to Search: ");
    scanf("%d", &targetId);

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == targetId) {
            printf(COL_GREEN "\n[Record Found]\n" COL_RESET);
            printf("Name:   %s\n", s.name);
            printf("Course: %s\n", s.course);
            printf("Email:  %s\n", s.email);
            printf("GPA:    %.2f\n", s.gpa);
            found = 1;
            break;
        }
    }

    if (!found) printf(COL_RED "\n[-] Student with ID %d not found.\n" COL_RESET, targetId);
    fclose(fp);
    pauseSystem();
}

// 4. UPDATE: The Direct Access Method (fseek)
void updateStudent() {
    printHeader("UPDATE RECORD");

    // "rb+" is CRITICAL here. It allows Read AND Write without truncating the file.
    FILE *fp = fopen(DATA_FILE, "rb+");

    if (!fp) {
        printf(COL_RED "Database file not found.\n" COL_RESET);
        pauseSystem();
        return;
    }

    int targetId, found = 0;
    Student s;

    printf("Enter ID to Update: ");
    scanf("%d", &targetId);

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == targetId) {
            found = 1;
            printf(COL_YELLOW "\nCurrent Data: %s (GPA: %.2f)\n" COL_RESET, s.name, s.gpa);
            printf("Enter New Name: ");
            clearInputBuffer();
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;

            printf("Enter New GPA: ");
            scanf("%f", &s.gpa);

            /**
             * MAGIC HAPPENS HERE:
             * 1. fread() moved the file pointer to the END of the current record.
             * 2. We use fseek() to move the pointer BACK by the size of one Student struct.
             * 3. fwrite() overwrites exactly those bytes.
             */
            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);

            printf(COL_GREEN "\n[+] Record updated in-place successfully.\n" COL_RESET);
            break;
        }
    }

    if (!found) printf(COL_RED "[-] ID not found.\n" COL_RESET);

    fclose(fp);
    pauseSystem();
}

// 5. DELETE: Temp File Method
void deleteStudent() {
    printHeader("DELETE RECORD");
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *temp = fopen(TEMP_FILE, "wb"); // Write Binary

    if (!fp || !temp) {
        printf(COL_RED "System Error: Cannot access files.\n" COL_RESET);
        return;
    }

    int targetId, found = 0;
    Student s;

    printf("Enter ID to Delete: ");
    scanf("%d", &targetId);

    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == targetId) {
            found = 1; // Skip writing this record to temp
        } else {
            fwrite(&s, sizeof(Student), 1, temp);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove(DATA_FILE);
        rename(TEMP_FILE, DATA_FILE);
        printf(COL_GREEN "\n[+] Record deleted.\n" COL_RESET);
    } else {
        remove(TEMP_FILE);
        printf(COL_RED "\n[-] ID not found.\n" COL_RESET);
    }
    pauseSystem();
}

// 6. STATISTICS: Advanced Feature
void showStatistics() {
    printHeader("CLASS ANALYTICS");
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) {
        printf("No data.\n");
        pauseSystem();
        return;
    }

    Student s;
    int count = 0;
    float totalGpa = 0;
    Student bestStudent = {0, "", "", "", 0.0};

    while (fread(&s, sizeof(Student), 1, fp)) {
        count++;
        totalGpa += s.gpa;
        if (s.gpa > bestStudent.gpa) {
            bestStudent = s;
        }
    }

    if (count > 0) {
        printf("Total Students: " COL_CYAN "%d\n" COL_RESET, count);
        printf("Class Average:  " COL_CYAN "%.2f\n" COL_RESET, totalGpa/count);
        printf("----------------------------------\n");
        printf("Top Performer:  " COL_GREEN "%s\n" COL_RESET, bestStudent.name);
        printf("Highest GPA:    " COL_GREEN "%.2f\n" COL_RESET, bestStudent.gpa);
    } else {
        printf("No records to analyze.\n");
    }

    fclose(fp);
    pauseSystem();
}

// 7. EXPORT: Convert Binary to Readable
void exportToCSV() {
    FILE *fp = fopen(DATA_FILE, "rb");
    FILE *csv = fopen(CSV_EXPORT, "w"); // Text mode for CSV

    if (!fp || !csv) {
        printf(COL_RED "File Error.\n" COL_RESET);
        return;
    }

    Student s;
    // Write CSV Header
    fprintf(csv, "ID,Name,Course,Email,GPA\n");

    while (fread(&s, sizeof(Student), 1, fp)) {
        fprintf(csv, "%d,%s,%s,%s,%.2f\n", s.id, s.name, s.course, s.email, s.gpa);
    }

    fclose(fp);
    fclose(csv);
    printf(COL_GREEN "\n[+] Data exported to '%s'. You can open this in Excel.\n" COL_RESET, CSV_EXPORT);
    pauseSystem();
}

// --- Helper Functions ---

int checkIdExists(int id) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (!fp) return 0;
    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int login() {
    char inputPass[50];
    int attempts = 3;

    while (attempts > 0) {
        system("cls || clear");
        printf("\n");
        printf(COL_BLUE "==================================\n" COL_RESET);
        printf(COL_BLUE "    SECURE STUDENT SYSTEM V2.0    \n" COL_RESET);
        printf(COL_BLUE "==================================\n" COL_RESET);
        printf("Attempts remaining: %d\n", attempts);
        printf("Enter Admin Password: ");

        // Simple password input
        scanf("%s", inputPass);

        if (strcmp(inputPass, ADMIN_PASS) == 0) {
            return 1;
        } else {
            printf(COL_RED "Incorrect Password!\n" COL_RESET);
            attempts--;
            pauseSystem();
        }
    }
    return 0;
}

void printHeader(const char* title) {
    system("cls || clear");
    printf(COL_YELLOW "\n=== %s ===\n" COL_RESET, title);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pauseSystem() {
    printf("\nPress any key to continue...");
    // Use _getch on Windows, getchar on others
    #ifdef _WIN32
        _getch();
    #else
        getchar();
        getchar(); // Sometimes needed to catch trailing newline
    #endif
}
