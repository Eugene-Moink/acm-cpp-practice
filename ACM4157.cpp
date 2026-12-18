#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n, q;
	cin >> n >> q;
	vector<int> a(n);
	for (int &x : a)
		cin >> x;

	while (q--)
	{
		int k, x;
		cin >> k >> x;
		int cnt = lower_bound(a.begin(), a.end(), x) - a.begin();
		if (cnt >= k)
			cout << "Yes\n";
		else
			cout << "No\n";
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