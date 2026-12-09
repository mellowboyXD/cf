#include <bits/stdc++.h>

using namespace std;
using ll = unsigned long long;

int main()
{
        ll n = 0;
        ll prev = 0;

        cin >> n;
        cin >> prev;
        n--;

        ll x = 0;
        ll moves = 0;
        for(ll i = 0; i < n; i++) {
                cin >> x;
                if (x < prev) {
                        moves += (prev - x);
                        x = prev;
                }
                prev = x;
        }

        cout << moves << endl;
}
