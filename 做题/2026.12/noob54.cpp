#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	string s1, s2;
	cin >> s1 >> s2;
	if (s2 == "elephant" && s1 == "tiger" || s2 == "tiger" && s1 == "cat" || s2 == "cat" && s1 == "mouse" || s2 == "mouse" && s1 == "elephant")
	{
		cout << "lose" << endl;
	}
	else if (s1 == "elephant" && s2 == "tiger" || s1 == "tiger" && s2 == "cat" || s1 == "cat" && s2 == "mouse" || s1 == "mouse" && s2 == "elephant")
	{
		cout << "win" << endl;
	}
	else
	{
		cout << "tie" << endl;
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