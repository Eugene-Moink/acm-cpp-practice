#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n;
	cin >> n;
	if (n == 2025 || n < 2025)
		cout << -1;
	else
	{
		cout << n - 2025;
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