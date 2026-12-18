#include <bits/stdc++.h>
using namespace std;

int cost(const vector<int> &b)
{
	int s = 0, m = 0;
	for (int v : b)
		s += (m = max(m, v));
	return s;
}

void solve()
{
	int n, x;
	cin >> n >> x;
	vector<int> a(n);
	for (int &v : a)
		cin >> v;

	for (int i = 1; i <= n; i++)
	{
		int ans = 0;
		for (int p = 0; p <= i; p++)
		{
			vector<int> b(a.begin(), a.begin() + p);
			b.push_back(x);
			b.insert(b.end(), a.begin() + p, a.begin() + i);
			ans = max(ans, cost(b));
		}
		cout << ans << " ";
	}
	cout << '\n';
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin >> t;
	while (t--)
		solve();
}