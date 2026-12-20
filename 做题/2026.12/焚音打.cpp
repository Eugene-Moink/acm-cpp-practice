#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	vector<pair<int, int>> g;
	int n;
	cin >> n;
	while (n--)
	{
		int a, b;
		cin >> a >> b;
		g.push_back({b, a});
	}

	sort(g.rbegin(), g.rend());
	ll sum = 0;
	for (int i = 0; i < g.size(); i++)
		sum += g[i].second - g[i].first * i;

	cout << sum << '\n';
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

/*
 *  #   #  ###  ##### #   # #   #
 *  ## ## #   #   #   ##  # #  #
 *  # # # #   #   #   # # # ###
 *  #   # #   #   #   #  ## #  #
 *  #   #  ###  ##### #   # #   #
 */