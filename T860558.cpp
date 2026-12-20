#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n, m;
	cin >> n >> m;
	vector<vector<ll>> grid(n, vector<ll>(m));
	for (int i = 0; i < m; i++)
	{
		cin >> grid[0][i];
	}
	for (int i = 1; i < n; i++)
	{
		cin >> grid[i][0];
	}

	for (int i = 0; i + 1 < n; i++)
	{
		for (int j = 0; j + 1 < m; j++)
		{
			ll ans = grid[i][j] + grid[i][j + 1] + grid[i + 1][j];
			grid[i + 1][j + 1] = 0 - ans;
		}
	}

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
			cout << grid[i][j] << ' ';

		cout << '\n';
	}
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}

/*
 *  #   #  ###  ##### #   # #   #
 *  ## ## #   #   #   ##  # #  #
 *  # # # #   #   #   # # # ###
 *  #   # #   #   #   #  ## #  #
 *  #   #  ###  ##### #   # #   #
 */