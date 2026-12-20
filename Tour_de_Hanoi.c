#include <stdio.h>
#include <time.h>

#define MAX_DISKS 100

int Array[3][MAX_DISKS];
int top[3];
int dep = 1;
int timeout_flag = 0;
clock_t start_time;

int checkTime() {
    double t = (double)(clock() - start_time) / CLOCKS_PER_SEC;
    if (t > 600) {  timeout_flag = 1; return 1; }
    return 0;
}

void initArray(int n) {
    top[0] = n;
    top[1] = 0;
    top[2] = 0;

    for (int i = 0; i < n; i++)
     Array[0][i] = n - i;
}

void moveDisk(char from, char to) {
    if (checkTime()) return;

    int a = from - 'A';
    int b = to - 'A';

    int disk = Array[a][top[a] - 1];

    top[a]--;
    Array[b][top[b]++] = disk;

    if (dep)
        printf("Move disk %d from %c -> %c\n",
               disk, from, to);
}

/* Question 1: Recursive */
void solve(int n, char from, char to, char via) {

    if (n == 0 || checkTime())
        return;

    solve(n - 1, from, via, to);

    if (timeout_flag) return;

    moveDisk(from, to);

    solve(n - 1, via, to, from);
}

void legalMove(int a, int b) {

    if (checkTime()) return;

    if (top[a] == 0) {
        moveDisk('A' + b, 'A' + a);
    }
    else if (top[b] == 0) {
        moveDisk('A' + a, 'A' + b);
    }
    else if (Array[a][top[a] - 1] <
             Array[b][top[b] - 1]) {
        moveDisk('A' + a, 'A' + b);
    }
    else {
        moveDisk('A' + b, 'A' + a);
    }
}

/* Question 2: Iterative */
void solveIterative(int n) {

    unsigned long long total = (1ULL << n) - 1;

    for (unsigned long long i = 1;
         i <= total && !timeout_flag; i++) {

        if (checkTime()) break;

        if (n % 2 == 1) {

            if (i % 3 == 1)
                legalMove(0, 2);
            else if (i % 3 == 2)
                legalMove(0, 1);
            else
                legalMove(2, 1);
        }
        else {

            if (i % 3 == 1)
                legalMove(0, 1);
            else if (i % 3 == 2)
                legalMove(0, 2);
            else
                legalMove(1, 2);
        }
    }
}

int main() {

    int n;
    clock_t start, end;
    double time_recursive, time_iterative;

    printf("Enter number of disks: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX_DISKS) {
        printf("Invalid number of disks.\n");
        return 1;
    }

    /* Recursive execution */
    printf("\n--- Recursive Solution ---\n");

    initArray(n);
    dep = 1;
    timeout_flag = 0;

    start_time = clock();

    solve(n, 'A', 'C', 'B');

    if (timeout_flag) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        return 0;
    }

    /* Iterative execution */
    printf("\n--- Iterative Solution ---\n");

    initArray(n);
    timeout_flag = 0;

    start_time = clock();

    solveIterative(n);

    if (timeout_flag) {
        printf("Execution time exceeded 10 minutes. Terminating process.\n");
        return 0;
    }

    /* Le temps d'exécution */

    printf("\n--- Le temps d'exécution ---\n");

    dep = 0;

    printf("\nN   Recursive   Iterative\n");

    for (int i = 3; i <= 11; i++) {

        /* Recursive time */
        timeout_flag = 0;

        start = clock();
        start_time = start;

        for (int j = 0; j < 1000000; j++) {
            initArray(i);
            solve(i, 'A', 'C', 'B');
        }

        end = clock();

        if (timeout_flag) {
            printf("Execution time exceeded 10 minutes. Terminating process.\n");
            return 0;
        }

        time_recursive =
            (double)(end - start) / CLOCKS_PER_SEC;

        /* Iterative time */
        timeout_flag = 0;

        start = clock();
        start_time = start;

        for (int j = 0; j < 1000000; j++) {
            initArray(i);
            solveIterative(i);
        }

        end = clock();

        if (timeout_flag) {
            printf("Execution time exceeded 10 minutes. Terminating process.\n");
            return 0;
        }

        time_iterative =(double)(end - start) / CLOCKS_PER_SEC;

        printf("%d   %.6f   %.6f\n", i, time_recursive, time_iterative);
    }

    return 0;
}