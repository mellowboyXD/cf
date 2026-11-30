#include <bits/stdc++.h>

using namespace std;
using ull = unsigned long long;

int main()
{
	ull n = 0;
	cin >> n;

	// general formula for arithmetic progression:
	// Sn = (n/2) * (2a + (n - 1) * d)
	ull sum = (n / 2.0) * (1 + n);

	ull k = 0;
	for (ull i = 0; i < n - 1; i++) {
		cin >> k;
		sum -= k;
	}

	cout << sum << endl;
	return 0;
}
