#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	string s;
	cin >> s;
	for (char &c : s)
	{
		c = tolower(c);
	}
	for (int i = 0; i + 2 < s.size(); i++)
	{
		if (s[i] == 'b' && s[i + 1] == 'o' && s[i + 2] == 'b')
		{
			cout << i;
			return;
		}
	}
	cout << -1;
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