#include <cs50.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (strlen(argv[1]) != 26)
    {
        printf("Key must have 26 Letters!\n");
        return 1;
    }

    for (int i = 0, len = strlen(argv[1]); i < len; i++)
    {
        if ((argv[1][i] < 65) || ((argv[1][i] > 90) && (argv[1][i] < 97)) || (argv[1][i] > 122))
        {
            printf("The key must only contain Alphabetical Characters!\n");
            return 1;
        }
    }

    for (int i = 0, len = strlen(argv[1]); i < len - 1; i++)
    {
        for (int j = i + 1; j < len; j++)
        {
            if (toupper(argv[1][j]) == toupper(argv[1][i]))
            {
                printf("Key must not have repeated letters!\n");
                return 1;
            }
        }
    }

    string plaintext = get_string("plaintext: ");

    char ciphertext[strlen(plaintext) + 1];

    for (int i = 0, len = strlen(plaintext); i < len; i++)
    {
        if (plaintext[i] > 64 && plaintext[i] < 91)
        {
            ciphertext[i] = toupper(argv[1][plaintext[i] - 65]);
        }
        else if (plaintext[i] > 96 && plaintext[i] < 123)
        {
            ciphertext[i] = tolower(argv[1][plaintext[i] - 97]);
        }
        else
        {
            ciphertext[i] = plaintext[i];
        }
    }

    ciphertext[strlen(plaintext)] = '\0';

    printf("ciphertext: %s\n", ciphertext);
    return 0;
}
