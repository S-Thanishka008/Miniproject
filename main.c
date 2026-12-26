#include <stdio.h>
#include <string.h>

/* Read one digit in the allowed range. Return 0 at end of input. */
int readNumber(const char *prompt, int min, int max, int *value)
{
    char line[100], first, extra;
    int ch;

    while (1)
    {
        printf("%s", prompt);
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL)
            return 0;

        if (strchr(line, '\n') == NULL && !feof(stdin))
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }
            printf("Input too long. Try again.\n");
            continue;
        }

        if (sscanf(line, " %c %c", &first, &extra) != 1 ||
            first < '0' || first > '9')
        {
            printf("Enter one digit.\n");
            continue;
        }
        if (first - '0' < min || first - '0' > max)
        {
            printf("Enter a number from %d to %d.\n", min, max);
            continue;
        }
        *value = first - '0';
        return 1;
    }
}

/* Patterns 1 and 2 use rows of stars. */
void starTriangle(int rows, int reverse)
{
    int i, j, count;
    for (i = 1; i <= rows; i++)
    {
        count = reverse ? rows - i + 1 : i;
        for (j = 1; j <= count; j++)
            printf("*");
        printf("\n");
    }
}

/* Patterns 3 and 4 use increasing or repeated numbers. */
void numberTriangle(int rows, int repeat)
{
    int i, j;
    for (i = 1; i <= rows; i++)
    {
        for (j = 1; j <= i; j++)
            printf("%d ", repeat ? i : j);
        printf("\n");
    }
}

/* Patterns 5 and 6 use spaces to center a star pyramid. */
void starPyramid(int rows, int reverse)
{
    int i, j, level;
    for (i = 1; i <= rows; i++)
    {
        level = reverse ? rows - i + 1 : i;
        for (j = 1; j <= rows - level; j++)
            printf(" ");
        for (j = 1; j <= 2 * level - 1; j++)
            printf("*");
        printf("\n");
    }
}

int main(void)
{
    int choice, rows;
    while (1)
    {
        printf("\n=== NUMBER PATTERN GENERATOR ===\n");
        printf("1. Increasing star triangle\n");
        printf("2. Decreasing star triangle\n");
        printf("3. Increasing number triangle\n");
        printf("4. Repeated number triangle\n");
        printf("5. Star pyramid\n");
        printf("6. Inverted star pyramid\n");
        printf("0. Exit\n");
        if (!readNumber("Enter choice: ", 0, 6, &choice) || choice == 0)
            break;
        if (!readNumber("Enter rows (1-9): ", 1, 9, &rows))
            break;
        switch (choice)
        {
            case 1: starTriangle(rows, 0); break;
            case 2: starTriangle(rows, 1); break;
            case 3: numberTriangle(rows, 0); break;
            case 4: numberTriangle(rows, 1); break;
            case 5: starPyramid(rows, 0); break;
            case 6: starPyramid(rows, 1); break;
        }
    }
    printf("Program ended.\n");
    return 0;
}
