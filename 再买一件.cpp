#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n;
	cin >> n;
	vector<ll> a(n);
	ll sum = 0;
	ll max_val = 0;
	for (ll &x : a)
	{
		cin >> x;
		sum += x;
		max_val = max(max_val, x);
	}

	ll now = sum - max_val;
	if (now <= max_val)
		cout << now;
	else
		cout << -1;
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