#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	int n;
	string s;
	cin >> n >> s;

	int ans = 0;
	for (int i = 0; i < n;)
	{
		if (i + 2 < n)
		{
			string ns = s.substr(i, 3);
			if (ns == "000")
				ans += 7;
			if (ns == "222")
				ans += 10;
			if (ns == "010" || ns == "101")
				ans += 6;

			i += 3;
		}

		else if (i + 1 < n)
		{
			string ns = s.substr(i, 2);
			if (ns == "01" || ns == "10")
				ans += 4;

			i += 2;
		}

		else if (s[i] - '0')
		{
			ans += s[i] - '0';
			i++;
		}
	}

	cout << ans << '\n';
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