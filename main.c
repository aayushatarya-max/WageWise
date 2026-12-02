#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_EMPLOYEES 50

typedef struct {
    int id;
    char name[50];
    int salary;  /* Whole rupees */
} Employee;

/* Consume the rest of a line. Only trailing spaces are allowed. */
int finishLine(void) {
    int ch;
    int clean = 1;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch != ' ' && ch != '\t' && ch != '\r') clean = 0;
    }
    return clean;
}

int readNumber(void) {
    int value;
    int matched = scanf("%9d", &value);  /* At most 9 digits */
    int clean = finishLine();
    if (matched != 1 || !clean) return -1;
    return value;
}

int inputEmployees(Employee employees[]) {
    printf("Number of employees (1-%d): ", MAX_EMPLOYEES);
    int count = readNumber();
    if (count < 1 || count > MAX_EMPLOYEES) {
        puts("Please use a count between 1 and 50.");
        return 0;
    }

    for (int i = 0; i < count; i++) {
        printf("\nEmployee %d\nID: ", i + 1);
        employees[i].id = readNumber();
        if (employees[i].id <= 0) {
            puts("ID must be a positive whole number of up to 9 digits.");
            return 0;
        }

        printf("Full name: ");
        char *name = employees[i].name;
        if (scanf("%49[^\r\n]", name) != 1 || !finishLine() ||
            name[strspn(name, " \t")] == '\0') {
            puts("Enter a name of 1 to 49 characters.");
            return 0;
        }

        printf("Salary (whole rupees): ");
        employees[i].salary = readNumber();
        if (employees[i].salary < 0) {
            puts("Salary must be zero or a positive whole number of up to 9 digits.");
            return 0;
        }
    }
    return count;
}

void swapEmployees(Employee *first, Employee *second) {
    Employee temp = *first;
    *first = *second;
    *second = temp;
}

int partition(Employee employees[], int low, int high) {
    int pivotSalary = employees[high].salary;
    int split = low;  /* Next slot for a salary larger than the pivot */
    for (int i = low; i < high; i++) {
        if (employees[i].salary > pivotSalary) {
            swapEmployees(&employees[split], &employees[i]);
            split++;
        }
    }
    swapEmployees(&employees[split], &employees[high]);
    return split;
}

void quickSort(Employee employees[], int low, int high) {
    if (low >= high) return;
    int pivot = partition(employees, low, high);
    quickSort(employees, low, pivot - 1);
    quickSort(employees, pivot + 1, high);
}

void displayEmployees(const Employee employees[], int count, bool showRanks) {
    int rank = 1;
    if (showRanks) printf("%-6s", "Rank");
    printf("%-10s %12s   %s\n", "ID", "Salary (Rs)", "Name");
    for (int i = 0; i < count; i++) {
        if (showRanks) {
            if (i > 0 && employees[i].salary != employees[i - 1].salary) rank = i + 1;
            printf("%-6d", rank);
        }
        printf("%-10d %12d   %s\n", employees[i].id, employees[i].salary, employees[i].name);
    }
}

int main(void) {
    Employee employees[MAX_EMPLOYEES];
    puts("Employee Salary Ranking System");
    int count = inputEmployees(employees);
    if (count == 0) return 1;

    puts("\nEmployee list (input order)");
    displayEmployees(employees, count, false);
    quickSort(employees, 0, count - 1);
    puts("\nSalary ranking (Quick Sort)");
    displayEmployees(employees, count, true);
    return 0;
}
