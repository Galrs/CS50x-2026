#include <cs50.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>

int calculate_sentences(string text);

int calculate_words(string text);

int calculate_letters(string text);

int coleman_index(int letters, int words, int sentences);

int main(void)
{
    string text = get_string("Text:\n");

    int sentences = calculate_sentences(text);

    int words = calculate_words(text);

    int letters = calculate_letters(text);

    int grade = coleman_index(letters, words, sentences);

    if (grade < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (grade >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", grade);
    }
}

int calculate_sentences(string text)
{
    int sentences = 0;

    for (int count = 0, text_len = strlen(text); count < text_len; count++)
    {
        if (text[count] == '.' || text[count] == '?' || text[count] == '!')
        {
            if (text[count - 1] == '.' || text[count - 1] == '?' || text[count - 1] == '!')
            {
                sentences += 0;
            }
            else
            {
                sentences++;
            }
        }
    }

    return sentences;
}

int calculate_words(string text)
{
    int words = 1;

    for (int count = 0, text_len = strlen(text); count < text_len; count++)
    {
        if (text[count] == ' ')
        {
            words++;
        }
        else
        {
            words += 0;
        }
    }

    return words;
}

int calculate_letters(string text)
{
    int letters = 0;

    for (int count = 0, text_len = strlen(text); count < text_len; count++)
    {
        if ((text[count] > 64 && text[count] < 91) || (text[count] > 96 && text[count] < 123))
        {
            letters++;
        }
        else
        {
            letters += 0;
        }
    }

    return letters;
}

int coleman_index(int letters, int words, int sentences)
{
    float result = 0.0588 * (((float) letters / words) * 100) - 0.296 * (((float) sentences / words) * 100) - 15.8 + 0.5;

    int coleman = result;

    return coleman;
}
