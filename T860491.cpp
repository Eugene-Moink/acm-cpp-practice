#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	string s;
	cin >> s;
	int last_y = -1, last_m = -1;

	int ans = INT_MAX;
	for (int i = 0; i < s.size(); i++)
	{
		if (s[i] == 'y')
			last_y = i;

		if (s[i] == 'm')
			last_m = i;

		if (last_m != -1 && last_y != -1)
			ans = min(abs(last_y - last_m) + 1, ans);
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