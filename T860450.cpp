#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
	int n, m;
	cin >> n >> m;
	vector<string> g(n, string(m, 'C'));
	char cur = 'A';

	for (int j = 0; j < m; j++)
	{
		g[0][j] = cur;
		cur = (cur == 'A' ? 'B' : 'A');
	}
	for (int i = 1; i < n; i++)
	{
		g[i][m - 1] = cur;
		cur = (cur == 'A' ? 'B' : 'A');
	}
	for (int j = m - 2; j >= 0; j--)
	{
		g[n - 1][j] = cur;
		cur = (cur == 'A' ? 'B' : 'A');
	}
	for (int i = n - 2; i >= 1; i--)
	{
		g[i][0] = cur;
		cur = (cur == 'A' ? 'B' : 'A');
	}

	for (int i = 0; i < n; i++)
		cout << g[i] << '\n';
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}