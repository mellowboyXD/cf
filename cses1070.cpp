#include <bits/stdc++.h>

using namespace std;
using ull = unsigned long long;

int main()
{
        ull n;
        cin >> n;

        if (n == 1) cout << 1 << endl;
        else if (n < 4) cout << "NO SOLUTION" << endl;
        else {
                // print all even numbers first
                for (ull i = 2; i <= n; i += 2) cout << i << " ";
                // then print all odd numbers
                for(ull i = 1; i <= n; i += 2) cout << i << " ";

                cout << endl;
        }
}
