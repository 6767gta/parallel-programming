#include <iostream>
#include <cmath>
#include <chrono>

using std::chrono::steady_clock;
using std::chrono::duration_cast;
using std::chrono::milliseconds;

bool IsPrime(int num)
{
    for (int i = 3; i < num; i++)
    {
        if (num % i == 0)
        {
            return false;
        }
    }

    return true;
}

int main()
{
    constexpr int n = 104729;

    int count = 0;

    auto start = steady_clock::now();
    #pragma omp parallel for schedule(guided) reduction(+:count)
    for (int i = 3; i <= n; i += 2)
    {
        if (IsPrime(i))
        {
            count += 1;
        }
    }

    std::cout << count + 1 << "\n";
    std::cout << duration_cast<milliseconds>(steady_clock::now() - start).count() << "\n"; 
}