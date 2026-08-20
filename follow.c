
Manaswitha Bongoni
11:37 AM (6 minutes ago)
to me

#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX 20

char prod[MAX][20];
char follow[20];
int n;

int isNonTerminal(char c)
{
    return (c >= 'A' && c <= 'Z');
}

int exists(char c, int k)
{
    int i;

    for (i = 0; i < k; i++)
    {
        if (follow[i] == c)
            return 1;
    }

    return 0;
}

void add(char c, int *k)
{
    if (!exists(c, *k))
        follow[(*k)++] = c;
}

void FOLLOW(char c, int *k)
{
    int i, j;
    char next;

    if (c == prod[0][0])
        add('$', k);

    for (i = 0; i < n; i++)
    {
        for (j = 2; prod[i][j] != '\0'; j++)
        {
            if (prod[i][j] == c)
            {
                if (prod[i][j + 1] != '\0')
                {
                    next = prod[i][j + 1];

                    if (!isNonTerminal(next))
                    {
                        add(next, k);
                    }
                    else
                    {
                        if (next == 'X' || next == 'Y')
                        {
                            if (next == 'X')
                            {
                                add('+', k);
                            }
                            else
                            {
                                add('*', k);
                            }

                            FOLLOW(prod[i][0], k);
                        }
                    }
                }
                else
                {
                    if (prod[i][0] != c)
                        FOLLOW(prod[i][0], k);
                }
            }
        }
    }
}

int main()
{
    int i, k;
    char ch;

    printf("Enter number of productions: ");
    scanf("%d", &n);

    printf("Enter productions:\n");
    printf("Use # for epsilon (example: X=#)\n");

    for (i = 0; i < n; i++)
    {
        scanf("%s", prod[i]);
    }

    while (1)
    {
        printf("\nEnter non-terminal (0 to exit): ");
        scanf(" %c", &ch);

        if (ch == '0')
            break;

        k = 0;

        FOLLOW(ch, &k);

        printf("FOLLOW(%c) = { ", ch);

        for (i = 0; i < k; i++)
        {
            printf("%c ", follow[i]);
        }

        printf("}\n");
    }

    return 0;
}
