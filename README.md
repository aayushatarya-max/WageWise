# Employee Salary Ranking System

A console-based DSA lab project in C. The user enters employee records and chooses Quick Sort or Heap Sort to rank employees from highest to lowest salary. Both algorithms are implemented in `main.c`.

## Run on Windows

Open PowerShell in the folder containing `main.c`. With GCC installed, run

```powershell
gcc -std=c11 -Wall -Wextra main.c -o ranking.exe
.\ranking.exe
```

## Try a ranking

Enter the employee count, then each employee's ID, full name and salary at the prompts. The array holds 1 to 50 employees. IDs are positive integers. Salaries are nonnegative whole rupees. Both numbers accept up to 9 digits. Names can include spaces.

For a four-employee demo, enter these records in the order shown.

| ID | Full name | Salary (Rs) | Expected rank |
| --- | --- | ---: | ---: |
| 101 | Asha Verma | 40000 | 3 |
| 102 | Ravi Kumar | 55000 | 1 |
| 103 | Neha Shah | 35000 | 4 |
| 104 | Aman Jain | 45000 | 2 |

Choose `1` for Quick Sort, then `2` for Heap Sort. Both display Ravi, Aman, Asha and Neha in that order. Each choice sorts a fresh copy of the original records. Enter `0` to exit.

## How the two sorts work

Each element of the array is an `Employee` struct. Swapping two structs moves their IDs and names along with their salaries. The following dry run uses salaries in thousands of rupees.

| Algorithm | Dry run on 40, 55, 35, 45 | Average time | Worst time |
| --- | --- | --- | --- |
| Quick Sort | The last salary, 45, is the pivot. The first partition gives `55, 45, 35, 40`. Sorting the last pair gives `55, 45, 40, 35`. | O(n log n) | O(n²) |
| Heap Sort | Building a min-heap gives `35, 45, 40, 55`. Each step puts the smallest remaining salary at the right end of the active heap. Moving 35, then 40, then 45 leaves `55, 45, 40, 35`. | O(n log n) | O(n log n) |

**Equal salaries share a rank.** If Asha also earns Rs 45000, the ranks become **1, 2, 2, 4**. Asha and Aman both receive rank 2 and may appear in either order.
