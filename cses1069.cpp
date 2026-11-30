#include <bits/stdc++.h>

using namespace std;
using ull = unsigned long long;

int main()
{
        string seq;
        cin >> seq;

        ull n = seq.size();
        ull cur = 1;
        ull res = 1;
        for(ull i = 1; i < n; i++) {
                if(seq[i - 1] != seq[i])
                        cur = 0;
                cur++;
                res = max(res, cur);
        }
        cout << res << endl;
        return 0;
}
