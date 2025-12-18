#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define NAME_LEN 50
#define DEPT_LEN 50
#define LINE_BUF 512
#define FILE_NAME "payroll.txt"

/* Policy constants - change as required */
#define WORKING_DAYS 22.0f
#define CASUAL_ALLOWED 2
#define SICK_ALLOWED 3
#define UNPAID_ALLOWED 0

// Structure to store employee details
struct Employee {
    int id;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    float basicPay;
    float allowance;
    float deduction;
    float netSalary;
    int casualLeaves;
    int sickLeaves;
    int unpaidLeaves;
};

// Function declarations
void addEmployee(struct Employee *empList, int *count);
void calculateDeductionAndSalary(struct Employee *e);
void displayEmployees(struct Employee *empList, int count);
void searchEmployee(struct Employee *empList, int count);
void editEmployee(struct Employee *empList, int count);
void sortByName(struct Employee *empList, int count);
void sortBySalary(struct Employee *empList, int count);
void saveToFile(struct Employee *empList, int count);
void loadFromFile(struct Employee *empList, int *count);
void clearStdin(void);
void trimNewline(char *s);

int main() {
    struct Employee empList[MAX];
    int count = 0;
    int choice;

    // Load existing records from file
    loadFromFile(empList, &count);

    while (1) {
        printf("\n===== EMPLOYEE PAYROLL MANAGEMENT SYSTEM =====\n");
        printf("1. Add New Employee\n");
        printf("2. Search Employee\n");
        printf("3. Display All Employees (ID, Name, Leaves & Deduction)\n");
        printf("4. Save Records to File\n");
        printf("5. Edit Employee Details\n");
        printf("6. Sort Employees by Name\n");
        printf("7. Sort Employees by Salary\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearStdin();
            continue;
        }
        clearStdin(); // remove leftover newline

        switch (choice) {
            case 1: addEmployee(empList, &count); break;
            case 2: searchEmployee(empList, count); break;
            case 3: displayEmployees(empList, count); break;
            case 4: saveToFile(empList, count); break;
            case 5: editEmployee(empList, count); break;
            case 6: sortByName(empList, count); break;
            case 7: sortBySalary(empList, count); break;
            case 8: printf("Exiting program...\n"); exit(0);
            default: printf("Invalid choice! Try again.\n");
        }
    }
    return 0;
}

void clearStdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void trimNewline(char *s) {
    size_t n = strlen(s);
    if (n > 0 && s[n - 1] == '\n') s[n - 1] = '\0';
}

// Add new employee
void addEmployee(struct Employee *empList, int *count) {
    if (*count >= MAX) {
        printf("Employee list is full (MAX = %d).\n", MAX);
        return;
    }

    struct Employee *e = &empList[*count];

    printf("\nEnter Employee ID: ");
    if (scanf("%d", &e->id) != 1) {
        printf("Invalid ID input.\n");
        clearStdin();
        return;
    }
    clearStdin();

    printf("Enter Employee Name: ");
    if (fgets(e->name, NAME_LEN, stdin) == NULL) {
        printf("Name input error.\n");
        return;
    }
    trimNewline(e->name);

    printf("Enter Department: ");
    if (fgets(e->department, DEPT_LEN, stdin) == NULL) {
        printf("Department input error.\n");
        return;
    }
    trimNewline(e->department);

    printf("Enter Basic Pay: ");
    if (scanf("%f", &e->basicPay) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
    printf("Enter Allowance: ");
    if (scanf("%f", &e->allowance) != 1) { printf("Invalid input.\n"); clearStdin(); return; }

    // Gather leaves (deduction is computed automatically)
    printf("\n-- Enter leave counts for this period (these will be used to compute deduction) --\n");
    printf("Casual leaves taken: ");
    if (scanf("%d", &e->casualLeaves) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
    printf("Sick leaves taken: ");
    if (scanf("%d", &e->sickLeaves) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
    printf("Unpaid leaves taken: ");
    if (scanf("%d", &e->unpaidLeaves) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
    clearStdin();

    calculateDeductionAndSalary(e);

    (*count)++;
    printf("Employee added successfully!\n");
}

// Calculates deduction from leaves and updates netSalary
void calculateDeductionAndSalary(struct Employee *e) {
    int excessCasual = e->casualLeaves > CASUAL_ALLOWED ? e->casualLeaves - CASUAL_ALLOWED : 0;
    int excessSick = e->sickLeaves > SICK_ALLOWED ? e->sickLeaves - SICK_ALLOWED : 0;
    int unpaid = e->unpaidLeaves; // unpaid allowed is defined as UNPAID_ALLOWED (0), treated as all chargeable here

    int totalChargeableLeaves = excessCasual + excessSick + unpaid;
    float perDayPay = 0.0f;
    if (WORKING_DAYS > 0.0f)
        perDayPay = e->basicPay / WORKING_DAYS;

    e->deduction = totalChargeableLeaves * perDayPay;
    e->netSalary = (e->basicPay + e->allowance) - e->deduction;
}

// Display all employees - now shows only ID, Name and leave-related fields
void displayEmployees(struct Employee *empList, int count) {
    if (count == 0) {
        printf("\nNo employee records found!\n");
        return;
    }

    printf("\n===== EMPLOYEE LEAVE SUMMARY =====\n");
    printf("(Policy: Casual allowed=%d, Sick allowed=%d, Unpaid allowed=%d, Working days=%.0f)\n",
           CASUAL_ALLOWED, SICK_ALLOWED, UNPAID_ALLOWED, WORKING_DAYS);
    for (int i = 0; i < count; i++) {
        struct Employee e = empList[i];
        printf("\nEmployee ID: %d\n", e.id);
        printf("Name: %s\n", e.name);
        printf("Casual Leaves Taken: %d  (Allowed: %d)\n", e.casualLeaves, CASUAL_ALLOWED);
        printf("Sick Leaves Taken: %d    (Allowed: %d)\n", e.sickLeaves, SICK_ALLOWED);
        printf("Unpaid Leaves Taken: %d  (Allowed: %d)\n", e.unpaidLeaves, UNPAID_ALLOWED);
        printf("Deduction (computed from excess/unpaid leaves): %.2f\n", e.deduction);
        printf("Net Salary (after deduction): %.2f\n", e.netSalary);
    }
}

// Search an employee (full detail output)
void searchEmployee(struct Employee *empList, int count) {
    int id, found = 0;
    printf("\nEnter Employee ID to search: ");
    if (scanf("%d", &id) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
    clearStdin();

    for (int i = 0; i < count; i++) {
        if (empList[i].id == id) {
            struct Employee e = empList[i];
            printf("\nEmployee Found:\n");
            printf("ID: %d\n", e.id);
            printf("Name: %s\n", e.name);
            printf("Department: %s\n", e.department);
            printf("Basic Pay: %.2f\n", e.basicPay);
            printf("Allowance: %.2f\n", e.allowance);
            printf("Casual Leaves: %d\n", e.casualLeaves);
            printf("Sick Leaves: %d\n", e.sickLeaves);
            printf("Unpaid Leaves: %d\n", e.unpaidLeaves);
            printf("Deduction (computed): %.2f\n", e.deduction);
            printf("Net Salary: %.2f\n", e.netSalary);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Employee with ID %d not found!\n", id);
}

// Edit employee details (recalculates deduction based on new leaves)
void editEmployee(struct Employee *empList, int count) {
    int id, found = 0;
    printf("\nEnter Employee ID to edit: ");
    if (scanf("%d", &id) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
    clearStdin();

    for (int i = 0; i < count; i++) {
        if (empList[i].id == id) {
            struct Employee *e = &empList[i];
            found = 1;

            printf("\nEditing Employee %d\n", id);
            printf("Current Name: %s\nEnter New Name (leave blank to keep): ", e->name);
            char tmpName[NAME_LEN];
            if (fgets(tmpName, NAME_LEN, stdin) != NULL) {
                trimNewline(tmpName);
                if (strlen(tmpName) > 0) strncpy(e->name, tmpName, NAME_LEN-1);
                e->name[NAME_LEN-1] = '\0';
            }

            printf("Current Department: %s\nEnter New Department (leave blank to keep): ", e->department);
            char tmpDept[DEPT_LEN];
            if (fgets(tmpDept, DEPT_LEN, stdin) != NULL) {
                trimNewline(tmpDept);
                if (strlen(tmpDept) > 0) strncpy(e->department, tmpDept, DEPT_LEN-1);
                e->department[DEPT_LEN-1] = '\0';
            }

            printf("Enter New Basic Pay (current %.2f): ", e->basicPay);
            if (scanf("%f", &e->basicPay) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
            printf("Enter New Allowance (current %.2f): ", e->allowance);
            if (scanf("%f", &e->allowance) != 1) { printf("Invalid input.\n"); clearStdin(); return; }

            printf("\n-- Update leave counts for this period --\n");
            printf("Casual leaves taken (current %d): ", e->casualLeaves);
            if (scanf("%d", &e->casualLeaves) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
            printf("Sick leaves taken (current %d): ", e->sickLeaves);
            if (scanf("%d", &e->sickLeaves) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
            printf("Unpaid leaves taken (current %d): ", e->unpaidLeaves);
            if (scanf("%d", &e->unpaidLeaves) != 1) { printf("Invalid input.\n"); clearStdin(); return; }
            clearStdin();

            calculateDeductionAndSalary(e);

            printf("Employee details updated successfully!\n");
           // clearStdin(); 
            break;
        }
    }

    if (!found)
        printf("Employee with ID %d not found!\n", id);
}

// Sort employees by name (lexicographical ascending)
void sortByName(struct Employee *empList, int count) {
    struct Employee temp;

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(empList[i].name, empList[j].name) > 0) {
                temp = empList[i];
                empList[i] = empList[j];
                empList[j] = temp;
            }
        }
    }

    printf("\nEmployees sorted by name!\n");
}

// Sort employees by netSalary (ascending). Change comparison for descending if needed.
void sortBySalary(struct Employee *empList, int count) {
    struct Employee temp;

    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (empList[i].netSalary > empList[j].netSalary) {
                temp = empList[i];
                empList[i] = empList[j];
                empList[j] = temp;
            }
        }
    }

    printf("\nEmployees sorted by salary (ascending)!\n");
}

// Save records to file using '|' as delimiter to allow spaces in fields
// Format:
// id|name|department|basic|allowance|deduction|net|casual|sick|unpaid
void saveToFile(struct Employee *empList, int count) {
    FILE *fp = fopen(FILE_NAME, "w");

    if (fp == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        struct Employee e = empList[i];
        fprintf(fp, "%d|%s|%s|%.2f|%.2f|%.2f|%.2f|%d|%d|%d\n",
                e.id, e.name, e.department,
                e.basicPay, e.allowance, e.deduction, e.netSalary,
                e.casualLeaves, e.sickLeaves, e.unpaidLeaves);
    }

    fclose(fp);
    printf("Records saved to %s successfully!\n", FILE_NAME);
}

// Load records from file
void loadFromFile(struct Employee *empList, int *count) {
    FILE *fp = fopen(FILE_NAME, "r");
    char line[LINE_BUF];

    if (fp == NULL) return;

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (*count >= MAX) {
            printf("Reached maximum capacity while loading file. Some records may not be loaded.\n");
            break;
        }
        struct Employee *e = &empList[*count];
        // expected format:
        // id|name|department|basic|allowance|deduction|net|casual|sick|unpaid
        int scanned = sscanf(line, "%d|%49[^|]|%49[^|]|%f|%f|%f|%f|%d|%d|%d",
                             &e->id, e->name, e->department,
                             &e->basicPay, &e->allowance, &e->deduction, &e->netSalary,
                             &e->casualLeaves, &e->sickLeaves, &e->unpaidLeaves);
        if (scanned == 10) {
            trimNewline(e->name);
            trimNewline(e->department);
            (*count)++;
        } else {
            // If parse failed, skip line (or optionally log)
        }
    }
    fclose(fp);
}
