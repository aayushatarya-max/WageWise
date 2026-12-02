#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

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
        printf("\nEmployee %d\n", i + 1);

do {
    printf("ID: ");
    employees[i].id = readNumber();

    if (employees[i].id <= 0) {
        if (feof(stdin) || ferror(stdin)) return 0;
        puts("Invalid ID. Enter a positive number of up to 9 digits.");
    }
} while (employees[i].id <= 0);

       char *name = employees[i].name;

while (1) {
    printf("Full name: ");
    int matched = scanf("%49[^\r\n]", name);
    int complete = finishLine();
    int hasLetter = 0;

    if (matched == 1 && complete) {
        for (int j = 0; name[j] != '\0'; j++) {
            if (isalpha((unsigned char)name[j])) {
                hasLetter = 1;
                break;
            }
        }
    }

    if (hasLetter) break;
    if (feof(stdin) || ferror(stdin)) return 0;
    puts("Enter a name of up to 49 characters with at least one letter.");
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

/* Move the smallest salary in this subtree to its root. */
void minHeapify(Employee employees[], int size, int root) {
    int smallest = root;
    int left = 2 * root + 1;
    int right = left + 1;
    if (left < size && employees[left].salary < employees[smallest].salary) {
        smallest = left;
    }
    if (right < size && employees[right].salary < employees[smallest].salary) {
        smallest = right;
    }
    if (smallest != root) {
        swapEmployees(&employees[root], &employees[smallest]);
        minHeapify(employees, size, smallest);
    }
}

void heapSort(Employee employees[], int count) {
    for (int root = count / 2 - 1; root >= 0; root--) {
        minHeapify(employees, count, root);
    }
    /* Fill the array from the right, starting with the lowest salary. */
    for (int end = count - 1; end > 0; end--) {
        swapEmployees(&employees[0], &employees[end]);
        minHeapify(employees, end, 0);
    }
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
    Employee ranked[MAX_EMPLOYEES];
    while (true) {
        puts("\n1. Quick Sort   2. Heap Sort   0. Exit");
        printf("Choice: ");
        int choice = readNumber();
        if (choice == 0 || (choice < 0 && (feof(stdin) || ferror(stdin)))) break;
        if (choice != 1 && choice != 2) {
            puts("Choose 1, 2 or 0.");
            continue;
        }
        /* Start each algorithm with the same original records. */
        for (int i = 0; i < count; i++) ranked[i] = employees[i];
        if (choice == 1) {
            quickSort(ranked, 0, count - 1);
            puts("\nSalary ranking (Quick Sort)");
        } else {
            heapSort(ranked, count);
            puts("\nSalary ranking (Heap Sort)");
        }
        displayEmployees(ranked, count, true);
    }
    return 0;
}