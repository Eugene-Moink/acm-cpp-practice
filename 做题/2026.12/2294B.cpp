#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
#define pb push_back
void solve()
{
	ll x, k;
	cin >> x >> k;

	if (k == 1)
	{
		if (x >= 1 && x <= 3)
			cout << "Yes\n";
		else
		{
			cout << "No\n";
		}
		return;
	}

	ll min_dist = 0, max_dist = 0;

	if (!(k & 1))
	{
		min_dist = 3 * (k / 2);
		max_dist = 5 * (k / 2);
	}
	else
	{
		min_dist = 3 * (k / 2) + 1;
		max_dist = 5 * (k / 2) + 3;
	}

	if (x < min_dist || x > max_dist)
	{
		cout << "No\n";
		return;
	}
	else
	{
		cout << "Yes\n";
	}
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