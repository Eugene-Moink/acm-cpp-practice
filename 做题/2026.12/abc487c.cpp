#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back

int grid[505][505];
bool visited[505][505][2];

void solve()
{
	int n;
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
			cin >> grid[i][j];
	}

	queue<tuple<int, int, int>> q;

	q.push({0, 0, 0});
	visited[0][0][0] = 1;

	int dist = 1;
	while (!q.empty())
	{
		int len = q.size();
		for (int i = 0; i < len; i++)
		{
			auto [x, y, state] = q.front();
			q.pop();

			if (x == n - 1 && y == n - 1)
			{
				cout << dist << '\n';
				return;
			}
			else
			{
				int dx[4] = {-1, 1, 0, 0};
				int dy[4] = {0, 0, -1, 1};
				for (int k = 0; k < 4; k++)
				{
					int nx = x + dx[k];
					int ny = y + dy[k];

					if ((nx >= 0 && nx <= n - 1) && (ny >= 0 && ny <= n - 1))
					{
						int nstate = 1 - state;
						bool ok = (state == 0) ? (grid[nx][ny] < grid[x][y]) : (grid[nx][ny] > grid[x][y]);

						if (ok && !visited[nx][ny][nstate])
						{
							visited[nx][ny][nstate] = 1;
							q.push({nx, ny, nstate});
						}
					}
				}
			}
		}
		dist++;
	}
	cout << -1 << '\n';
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