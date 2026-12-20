#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;

void solve()
{
	int n;
	cin >> n;
	vector<int> a(n);
	for (int &x : a)
	{
		cin >> x;
	}

	int best9 = INT_MAX, c1 = INT_MAX, c2 = INT_MAX;
	for (int x : a)
	{
		best9 = min(best9, (9 - x % 9) % 9);
		int c3 = (3 - x % 3) % 3;
		if (c3 < c1)
		{
			c2 = c1;
			c1 = c3;
		}
		else if (c3 < c2)
		{
			c2 = c3;
		}
	}

	int ans = best9;
	if (c2 != INT_MAX)
	{
		ans = min(ans, c1 + c2);
	}
	cout << ans << '\n';
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int t;
	cin >> t;
	while (t--)
	{
		solve();
	}
	return 0;
}