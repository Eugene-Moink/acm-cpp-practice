#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
#define pb push_back
void solve()
{
	int n, k, m;
	cin >> n >> k >> m;

	vector<int> a(n);
	for (int i = 0; i < n; i++)
		a[i] = i;

	int start = k;
	while ((int)a.size() > 1)
	{
		int len = (int)a.size();
		int pos = (start + m - 1) % len;

		a.erase(a.begin() + pos);
		start = pos % a.size();
	}

	cout << a[0] << '\n';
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