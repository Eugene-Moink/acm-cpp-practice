#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;

void solve()
{
	int n;
	cin >> n;

	map<int, pair<int, int>> last;
	int left = 1;
	ll ans = 0;

	for (int i = 1; i <= n; i++)
	{
		int x;
		cin >> x;

		auto &[p, q] = last[x];
		if (p > 0 && p >= left - 1)
			ans++;
		if (q > 0 && q >= left - 1)
			ans++;

		left = max(left, p + 1);
		q = p;
		p = i;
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

/*
 *  #   #  ###  ##### #   # #   #
 *  ## ## #   #   #   ##  # #  #
 *  # # # #   #   #   # # # ###
 *  #   # #   #   #   #  ## #  #
 *  #   #  ###  ##### #   # #   #
 */