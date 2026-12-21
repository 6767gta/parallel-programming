#include <omp.h>
#include <iostream>
#include <chrono>
#include <cmath>

using std::chrono::steady_clock;
using std::chrono::duration_cast;
using std::chrono::milliseconds;

double Single()
{
    double sum = 0;

    for (unsigned long long n = 0; n < 100'000'000; n++)
    {
        sum += (n % 2 == 0 ? 1 : -1) * 1. / (2. * n + 1);
    }

    return sum;
}

double Atomic()
{
    double sum = 0;

    #pragma omp parallel for    
    for (unsigned long long n = 0; n < 100'000'000; n++)
    {
        #pragma omp atomic
        sum += (n % 2 == 0 ? 1 : -1) * 1. / (2. * n + 1);
    }

    return sum;
}


double Critical()
{
    double sum = 0;

    #pragma omp parallel for    
    for (unsigned long long n = 0; n < 100'000'000; n++)
    {
        #pragma omp critical
        sum += (n % 2 == 0 ? 1 : -1) * 1. / (2. * n + 1);
    }

    return sum;
}

double Parallel()
{
    double sum = 0;

    #pragma omp parallel for 
    for (unsigned long long n = 0; n < 100'000'000; n++)
    {
        sum += (n % 2 == 0 ? 1 : -1) * 1. / (2. * n + 1);
    }

    return sum;
}

double Reduction()
{
    double sum = 0;

    #pragma omp parallel for reduction(+:sum)    
    for (unsigned long long n = 0; n < 100'000'000; n++)
    {
        sum += (n % 2 == 0 ? 1 : -1) * 1. / (2. * n + 1);
    }

    return sum;
}

int main(int argc, char* argv[])
{
    if (argc < 2)
    {
        std::cout << "Provide valid params: <S> - Single, <P> - Parallel, <C> - Critical, <A> - Atomic, <R> - Reduction";
    }
    
    auto start = steady_clock::now();
    double pi = argv[1][0] == 'R'
        ? Reduction()
        : argv[1][0] == 'C'
        ? Critical()
        : argv[1][0] == 'P'
        ? Parallel()
        : argv[1][0] == 'A'
        ? Atomic()
        : argv[1][0] == 'S'
        ? Single()
        : -1;

    std::cout << pi * 4. << "\n";
    std::cout << duration_cast<milliseconds>(steady_clock::now() - start).count() << "\n"; 
}
