#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
#define pb push_back
void solve()
{

	string s;
	cin >> s;
	char c = s[0];

	if (c == '1')
		cout << 1 << '\n';
	else if (c == '2')
		cout << 2 << '\n';
	else if (c == '4')
		cout << 3 << '\n';
	else if (c == '5')
		cout << 4 << '\n';
	else if (c == '7')
		cout << 5 << '\n';
	else if (c == '8')
		cout << 6 << '\n';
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