#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	int n;
	double x;
	cin >> n >> x;

	double nx = log(x);
	double ans;
	if (n == 4)
		ans = nx * 0.91 - x * x * 0.21 + 0.97 * x + 1.39;
	else if (n == 5)
		ans = nx * 1.09 - x * x * 0.27 + 1.04 * x + 1.67;
	else
		ans = nx * 0.66 - x * x * 0.21 + 1.14 * x + 0.97;

	cout << fixed << setprecision(2) << ans << '\n';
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