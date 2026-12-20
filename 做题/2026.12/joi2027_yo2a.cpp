#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n;
	cin >> n;
	map<ll, ll> cnt;
	for (int i = 0; i < n; i++)
	{
		ll x;
		cin >> x;
		cnt[x]++;
	}

	ll ans = 0;
	for (auto p : cnt)
	{
		ans += p.second / 3;
	}
	cout << ans << '\n';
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