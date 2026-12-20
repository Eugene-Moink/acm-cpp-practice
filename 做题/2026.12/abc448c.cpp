#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n, q;
	cin >> n >> q;
	vector<pair<int, int>> a;
	for (int i = 0; i < n; i++)
	{
		int x;
		cin >> x;
		a.push_back({x, i});
	}
	sort(a.begin(), a.end());

	vector<pair<int, int>> find;
	for (int i = 0; i < 6; i++)
		find.push_back(a[i]);

	while (q--)
	{
		int m;
		cin >> m;
		vector<int> tmp(m);
		for (int &x : tmp)
			cin >> x;

		for (int i = 0; i < 6; i++)
		{
			bool removed = 0;
			for (int j = 0; j < m; j++)
			{
				if (tmp[j] == find[i].second + 1)
					removed = 1;
			}

			if (!removed)
			{
				cout << find[i].first << '\n';
				break;
			}
		}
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