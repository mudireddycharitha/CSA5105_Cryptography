
#include <stdio.h>
#include <string.h>
#include <ctype.h>

char matrix[5][5];

void createMatrix(char key[])
{
    int used[26] = {0};
    int i, j, k = 0;
    char c;

    used['J' - 'A'] = 1;

    for (i = 0; i < strlen(key); i++)
    {
        c = toupper(key[i]);

        if (c == 'J')
            c = 'I';

        if (c >= 'A' && c <= 'Z' && !used[c - 'A'])
        {
            matrix[k / 5][k % 5] = c;
            used[c - 'A'] = 1;
            k++;
        }
    }

    for (c = 'A'; c <= 'Z'; c++)
    {
        if (!used[c - 'A'])
        {
            matrix[k / 5][k % 5] = c;
            k++;
        }
    }
}

void findPosition(char c, int *row, int *col)
{
    int i, j;

    if (c == 'J')
        c = 'I';

    for (i = 0; i < 5; i++)
        for (j = 0; j < 5; j++)
            if (matrix[i][j] == c)
            {
                *row = i;
                *col = j;
                return;
            }
}

int main()
{
    char key[100], text[200], result[200];
    int i, r1, c1, r2, c2, n = 0;

    printf("Enter keyword: ");
    scanf("%s", key);

    printf("Enter plaintext: ");
    scanf("%s", text);

    createMatrix(key);

    for (i = 0; text[i]; i++)
    {
        char c = toupper(text[i]);

        if (c >= 'A' && c <= 'Z')
        {
            if (c == 'J')
                c = 'I';

            if (n > 0 && n % 2 == 1 &&
                result[n - 1] == c)
                result[n++] = 'X';

            result[n++] = c;
        }
    }

    if (n % 2 != 0)
        result[n++] = 'X';

    result[n] = '\0';

    for (i = 0; i < n; i += 2)
    {
        findPosition(result[i], &r1, &c1);
        findPosition(result[i + 1], &r2, &c2);

        if (r1 == r2)
        {
            result[i] = matrix[r1][(c1 + 1) % 5];
            result[i + 1] = matrix[r2][(c2 + 1) % 5];
        }
        else if (c1 == c2)
        {
            result[i] = matrix[(r1 + 1) % 5][c1];
            result[i + 1] = matrix[(r2 + 1) % 5][c2];
        }
        else
        {
            result[i] = matrix[r1][c2];
            result[i + 1] = matrix[r2][c1];
        }
    }

    printf("Encrypted text: %s\n", result);

    return 0;
}
