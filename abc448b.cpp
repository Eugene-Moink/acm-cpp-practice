#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int m, n;
	cin >> n >> m;
	vector<ll> have(m);
	for (ll &x : have)
		cin >> x;

	ll sum = 0;
	while (n--)
	{
		int a, b;
		cin >> a >> b;
		a--;
		if (have[a] >= b)
		{
			sum += b;
			have[a] -= b;
		}
		else
		{
			int use = min(have[a], (ll)b);
			sum += use;
			have[a] -= use;
		}
	}
	cout << sum;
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