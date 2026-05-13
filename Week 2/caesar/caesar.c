#include <cs50.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    if (argv[1] < 0)
    {
        printf("Key must be a non-negative integer\n");
        return 1;
    }

    for (int i = 0, len = strlen(argv[1]); i < len; i++)
    {
        if (argv[1][i] < 48 || argv[1][i] > 57)
        {
            printf("Usage: ./caesar key\n");
            return 1;
        }
    }

    int key = (atoi(argv[1])) % 26; // this line converts the second argument which is a string, to an int and then takes its module of 26

    string plaintext = get_string("plaintext: ");

    char ciphertext[strlen(plaintext) + 1]; //creating a char array with same size as plaintext (including null terminator) since strings can't be copied this way

    for (int i = 0, len = strlen(plaintext); i < len; i++)
    {
        if ((plaintext[i] > 64 && plaintext[i] < 91))
        {
            if ((plaintext[i] + key) > 90)
            {
                ciphertext[i] = 64 + ((plaintext[i] + key) - 90);
            }
            else
            {
                ciphertext[i] = (plaintext[i] + key);
            }
        }
        else if ((plaintext[i] > 96 && plaintext[i] < 123))
        {
            if ((plaintext[i] + key) > 122)
            {
                ciphertext[i] = 96 + ((plaintext[i] + key) - 122);
            }
            else
            {
                ciphertext[i] = (plaintext[i] + key);
            }
        }
        else
        {
            ciphertext[i] = plaintext[i];
        }
    }

    ciphertext[strlen(plaintext)] = '\0'; //Adding a null character at the very end to end the ciphertext char array

    printf("ciphertext: %s\n", ciphertext);

    return 0;
}
