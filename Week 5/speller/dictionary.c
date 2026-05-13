// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 702;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    int hashed = hash(word);

    if (table[hashed] == NULL)
    {
        return false;
    }
    else
    {
        node *pointer = table[hashed];

        int len = strlen(word);

        char lower_word[len + 1];

        for (int i = 0; i < len; i++)
        {
            lower_word[i] = tolower(word[i]);
        }

        lower_word[len] = '\0';

        while (pointer != NULL)
        {
            if (strcmp(lower_word, pointer->word) == 0)
            {
                return true;
            }
            else
            {
                pointer = pointer->next;
            }
        }

        return false;
    }

}

// Hashes word to a number
unsigned int hash(const char *word)
{
    if (strlen(word) == 1)
    {
        return tolower(word[0]) - 'a';
    }
    else if (strlen(word) > 1)
    {
        return ((26) + ((tolower(word[0]) - 'a') * 26) + (tolower(word[1]) - 'a'));
    }
    printf("Could not hash word: %s\n", word);
    return 1;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    FILE *source = fopen(dictionary, "r");
    if (source == NULL)
    {
        printf("Could not load dictionary!\n");
        return false;
    }

    char dic_word[LENGTH + 1];

    while(fscanf(source, "%s", dic_word) != EOF)
    {
       node *n = malloc(sizeof(node));
       if (n == NULL)
       {
            printf("Could not create node\n");
            return false;
       }

       strcpy(n->word, dic_word);

       int hashed = hash(dic_word);

       n->next = table[hashed];

       table[hashed] = n;
           //Insert the new node into the hash table (using the index specified by its hash value)
       //}
    }

    fclose(source);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    int word_count = 0;

    for (int bucket_count = 0; bucket_count < 702; bucket_count++)
    {
        if (table[bucket_count] == NULL)
        {
            word_count += 0;
        }
        else
        {
            node *pointer = table[bucket_count];

            while (pointer != NULL)
            {
                pointer = pointer->next;
                word_count++;
            }
        }
    }
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int count = 0; count < 702; count++)
    {
        if (table[count] != NULL)
        {
             node *pointer = table[count];

             node *holder = table[count]->next;

             while (pointer != NULL)
             {
                free(pointer);

                pointer = holder;

                if (holder != NULL)
                {
                    holder = holder->next;
                }
             }

        }
    }
    return true;
}
