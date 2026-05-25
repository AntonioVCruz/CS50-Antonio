#include <cs50.h>
#include <stdio.h>

int count_digits(long digits);
int cheksum_part_1(long digits, int count);
int cheksum_part_2(long digits, int count);
int multiply_checksum(int dezena);
int add(int a, int b);
int checksum_test(int a);
int amex_test(long digits, int count);
int master_test(long digits, int count);
int visa_test(long digits, int count);

// 1. identificar numero de digitos 2. verificar checksum
int main(void)
{
    long d;
    printf("Enter credit card number: ");
    scanf("%ld", &d);
    int a = count_digits(d);
    int b = cheksum_part_1(d, a);
    int c = cheksum_part_2(d, a);
    int z = add(b, c);
    int x = checksum_test(z);

    if (x == 0)
    {
        printf("INVALID\n");
    }

    else if (x == 1)
    {
        int v;
        if (a == 13)
        {
            v = visa_test(d, a);
            if (v == 1)
            {
                printf("VISA\n");
            }
            else
            {
                printf("INVALID\n");
            }
        }

        else if (a == 15)
        {
            int e = amex_test(d, a);
            if (e == 1)
            {
                printf("AMEX\n");
            }
            else
            {
                printf("INVALID\n");
            }
        }

        else if (a == 16)
        {
            int m = master_test(d, a);
            if (m == 1)
            {
                printf("MASTERCARD\n");
            }
            else
            {
                v = visa_test(d, a);
                if (v == 1)
                {
                    printf("VISA\n");
                }
                else
                {
                    printf("INVALID\n");
                }
            }
        }

        else
        {
            printf("INVALID\n");
        }
    }
}

int count_digits(long digits)
{
    int count = 0;
    while(digits != 0)
    {
        digits /= 10;
        count++;
    }
    return count;
}

// Quebra sequencia de digitps e os soma
int cheksum_part_1(long digits, int count)
{
    int l = count / 2;
    int c = 0;
    do
    {
        int n = digits % 100;
        digits /= 100;
        int m = n / 10;
        m *= 2;

        if ( m > 9)
        {
            int k = multiply_checksum(m);
            c += k;
        }
        else
        {
            c += m;
        }

        l--;
    }
    while(l > 0);

    printf("check sum 1 = %i\n", c);
    return c;
}

int multiply_checksum(int dezena)
{
    int c = 0;
    for(int l = 0; l < 2; l++)
    {
        int n = dezena % 10;
        c += n;
        dezena /= 10;
    }

    return c;
}

// Quebra sequencia de digitps e os soma
int cheksum_part_2(long digits, int count)
{
    int l = count / 2;
    int c = digits % 10;
    digits /= 10;
    do
    {
        int n = digits % 100;
        int m = n / 10;
        digits /= 100;
        c += m;
        l--;
    }
    while(l > 0);

    printf("check sum 2 = %i\n", c);
    return c;
}

int add(int a, int b)
{
    return a + b;
}

int checksum_test (int a)
{
    int v = a % 10;
    printf("check test 1 = %i\n", v);
    if (v == 0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int amex_test(long digits, int count)
{
    int i;
    for(int p = 0; p < count - 2; p++)
    {
        digits /= 10;
        i = digits;
    }

    if (i == 34 || i == 37)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int master_test(long digits, int count)
{
    int i;
    for(int p = 0; p < count - 2; p++)
    {
        digits /= 10;
        i = digits;
    }

    if (i == 51 || i == 52 || i == 53 || i == 54 || i == 55)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

int visa_test(long digits, int count)
{
    int i;
    for(int p = 0; p < count - 1; p++)
    {
        digits /= 10;
        i = digits;
    }

    if (i == 4)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}
