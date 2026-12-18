#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n;
	cin >> n;
	vector<string> s = {"Kato_Shoko", "Kato_Shoko", "koishiYun",
						"Kato_Shoko", "Kato_Shoko", "koishiYun"};
	;
	while (n--)
	{
		int x;
		cin >> x;
		cout << s[x - 1] << '\n';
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