#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

void solve()
{
	string S, T, U;
	cin >> S >> T >> U;

	bool first = (U[0] == S[0] || U[0] == S[1]);
	bool second = (U[1] == T[0] || U[1] == T[1]);

	cout << ((first && second) ? "Yes" : "No") << "\n";
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}