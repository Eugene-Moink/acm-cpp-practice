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
	for (int i = 0; i <= n;)
	{
		int j = i + 1;
		while (j <= n && s[j] == s[i])
		{
			j++;
		}
		if (j - i >= 2)
		{
			ans++;
		}
		i = j;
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