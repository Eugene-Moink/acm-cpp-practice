#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back

void solve()
{
	int n, m;
	cin >> n >> m;

	vector<string> grid(n);
	for (int i = 0; i < n; i++)
		cin >> grid[i];

	int dx[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
	int dy[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < m; j++)
		{
			if (grid[i][j] == '*')
			{
				cout << '*';
				continue;
			}
			int cnt = 0;
			for (int k = 0; k < 8; k++)
			{
				int ni = i + dx[k], nj = j + dy[k];
				if (ni < 0 || ni >= n || nj < 0 || nj >= m)
					continue;
				if (grid[ni][nj] == '*')
					cnt++;
			}
			cout << cnt;
		}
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