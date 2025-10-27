#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_N 20

typedef struct
{
    int row;
    int col;
    int board[MAX_N];
} State;

bool is_safe(int board[], int row, int col)
{
    for (int i = 0; i < row; i++)
    {
        if (board[i] == col || abs(board[i] - col) == abs(i - row))
            return false;
    }
    return true;
}

void print_solution(int board[], int n, int solution_number)
{
    printf("Solution #%d:\n", solution_number);
    printf("  ");
    for (int j = 0; j < n; j++)
        printf("%2d", j);
    printf("\n");

    for (int i = 0; i < n; i++)
    {
        printf("%2d ", i);
        for (int j = 0; j < n; j++)
        {
            if (board[i] == j)
                printf(" Q");
            else
                printf(" .");
        }
        printf("\n");
    }
    printf("\n");
}

void solve_n_queens(int n)
{
    State stack[MAX_N * MAX_N];
    int top = -1;
    int solutions = 0;

    // Initial state
    State initial = {0, 0, {0}};
    top++;
    stack[top] = initial;

    while (top >= 0)
    {
        State current = stack[top];
        top--;

        int row = current.row;
        int col = current.col;

        while (col < n)
        {
            if (is_safe(current.board, row, col))
            {
                current.board[row] = col;

                if (row == n - 1)
                {
                    solutions++;
                    print_solution(current.board, n, solutions);
                }
                else
                {
                    State next;
                    next.row = row + 1;
                    next.col = 0;
                    for (int i = 0; i <= row; i++)
                    {
                        next.board[i] = current.board[i];
                    }
                    top++;
                    stack[top] = next;
                }
            }
            col++;
        }
    }

    printf("Total solutions found: %d\n", solutions);
}

int main()
{
    int n;
    printf("Enter the value of N (1 to %d): ", MAX_N);
    scanf("%d", &n);

    if (n < 1 || n > MAX_N)
    {
        printf("Invalid input. N must be between 1 and %d.\n", MAX_N);
        return 1;
    }

    solve_n_queens(n);
    return 0;
}