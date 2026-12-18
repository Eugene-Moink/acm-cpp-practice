#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	bool m = 0, j = 0, d = 0;
	string s1 = "#...#", s2 = "....#", s3 = "####.";
	for (int i = 0; i < 5; i++)
	{
		string s;
		cin >> s;
		if (i == 0 && s == s1)
			m = 1;
		else if (i == 0 && s == s2)
			j = 1;
		else if (i == 0 && s == s3)
			d = 1;
	}
	if (m)
		cout << 'M';
	else if (j)
		cout << 'J';
	else
		cout << 'D';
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