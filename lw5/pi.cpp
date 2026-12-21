#include <omp.h>
#include <iostream>
#include <chrono>
#include <cmath>

int main()
{
    double sum = 0;
    
    #pragma omp parallel 
    {
        for (unsigned long long n = 0; n < 1'000'000'0; n++)
        {
            sum += (n % 2 == 0 ? 1 : -1) * 1. / (2. * n + 1);
        }

    }
    std::cout << sum * 4. << "\n";

}