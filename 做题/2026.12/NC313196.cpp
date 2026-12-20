#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	string s;
	cin >> s;
	bool zero = 0, five = 0, len2 = 0;
	for (char c : s)
	{
		if (c == '0')
			zero = 1;

		if (c == '5')
			five = 1;
	}

	int len = s.size();
	if (len >= 2)
		len2 = 1;

	if (five || (zero && len2))
		cout << "YES\n";
	else
		cout << "NO\n";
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