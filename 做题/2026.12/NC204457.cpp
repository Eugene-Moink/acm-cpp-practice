#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
	int n;
	cin >> n;
	int val_max = INT_MIN, val_min = INT_MAX;
	for (int i = 0; i < n; i++)
	{
		int x;
		cin >> x;
		val_max = max(val_max, x);
		val_min = min(val_min, x);
	}
	cout << val_max - val_min;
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