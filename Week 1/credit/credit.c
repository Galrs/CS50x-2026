#include <cs50.h>
#include <stdio.h>

long get_number(void);
bool verify_number(long number);
int detect_type(long number);

int main(void)
{
    long number = get_number();

    if (verify_number(number))
    {
        int type = detect_type(number);

        if (type == 3)
        {
            printf("AMEX\n");
        }
        else if (type == 4)
        {
            printf("VISA\n");
        }
        else if (type == 5)
        {
            printf("MASTERCARD\n");
        }
       else if (type == (-1))
        {
            printf("INVALID\n");
            return 0;
        }
    }
    else
    {
        printf("INVALID\n");
        return 0;
    }
}

long get_number(void)
{
    long number;

    do
    {
        number = get_long("Number: ");
    }
    while (number < 0);

    return number;
}

bool verify_number(long number)
{
    int sum = 0;

    while (number > 0)
    {
        sum += (number % 10);
        number = (number / 10);

        int special = ((number % 10) * 2);
        if (special > 9)
        {
            sum += (special % 10);
            sum += (special / 10);
        }
        else
        {
            sum += special;
        }
        number = (number / 10);
    }

    if ((sum % 10) == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int detect_type(long number)
{
    int type;

    if ((number > 339999999999999 && number < 350000000000000) || (number > 369999999999999 && number < 380000000000000))
    {
        type = 3;
    }

    else if (number > 5099999999999999 && number < 5600000000000000)
    {
        type = 5;
    }

    else if ((number > 3999999999999 && number < 5000000000000) || (number > 3999999999999999 && number < 5000000000000000))
    {
        type = 4;
    }

    else
    {
        type = (-1);
    }

    return type;
}
