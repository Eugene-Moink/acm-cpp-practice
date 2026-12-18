#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n, x;
	cin >> n >> x;
	vector<int> a(n);
	for (int &x : a)
		cin >> x;

	for (int val : a)
	{
		if (val < x)
		{
			x = val;
			cout << 1 << '\n';
		}
		else
			cout << 0 << '\n';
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