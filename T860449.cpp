#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
	ll m;
	cin >> m;
	ll base = 1;
	while (m >= base * 10)
	{
		base *= 10;
	}
	if (m == base)
		cout << base + 1 << '\n';
	else
		cout << base << '\n';
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}