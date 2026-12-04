#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
#define pb push_back
void solve()
{
	int n;
	cin >> n;
	string s, t;
	cin >> s >> t;
	for (int i = 0; i < n; i++)
	{
		if (s[i] == t[i])
			continue;

		else if ((s[i] == 'O' || s[i] == '0') && (t[i] == 'O' || t[i] == '0'))
			continue;

		else if ((s[i] == 'l' || s[i] == 'I' || s[i] == '1') && (t[i] == 'l' || t[i] == 'I' || t[i] == '1'))
			continue;

		else
		{
			cout << "NO" << '\n';
			return;
		}
	}
	cout << "YES" << '\n';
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