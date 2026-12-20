#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	ll a, b;
	cin >> a >> b;
	ll top = (a - 1) / 2;
	ll t1 = top, t2 = top + 1;
	ll ans1 = -t1 * t1 + (a - 1) * t1;
	ll ans2 = -t2 * t2 + (a - 1) * t2;
	cout << max(ans1, ans2) * b << '\n';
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