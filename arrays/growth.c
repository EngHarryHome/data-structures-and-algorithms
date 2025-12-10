#include <stdio.h>
#include <math.h>

long factorial(int n)
{
    if (n == 0 || n == 1)
    {
        return 1;
    }
    int result = 1;
    for (int i = 2; i <= n; i++)
    {
        result = result * i;
    }
    return result;
}

int main(void)
{
    int n;
    while (1)
    {
        printf("Enter an integer: ");
        scanf("%d", &n);
        
        if (n < 0)
        {
            printf("Godbye!\n");
            break;
        }

        printf("For n = %d:\n", n);
        printf("log(n)     = %.0f\n", log(n));
        printf("sqrt(n)    = %.0f\n", sqrt(n));
        printf("n          = %d\n", n);
        printf("n * log(n) = %.0f\n", n * log(n));
        printf("n^2        = %d\n", n * n);
        printf("n^3        = %d\n", n * n * n);
        printf("2^n        = %.0f\n", pow(2, n));
        printf("n!         = %ld\n", factorial(n));
        printf("n^n        = %.0f\n", pow(n, n));
    }
    return 0;
}
