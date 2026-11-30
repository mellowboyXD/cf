#include <bits/stdc++.h>

typedef unsigned long long ull;

int main()
{
        ull n = 0;
        std::cin >> n;
        while(n != 1) {
                std::cout << n << " ";
                if (n % 2 == 0)
                        n /= 2;
                else
                        n = n * 3 + 1;

        }
        std::cout << 1 << std::endl;
}
