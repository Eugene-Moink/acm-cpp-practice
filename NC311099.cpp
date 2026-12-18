#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	string a, b;
	cin >> a >> b;
	pair<int, int> na = {0, 0}, nb = {0, 0};
	if (a.back() == '+')
	{
		na.first = stoi(a.substr(0, (int)a.size() - 1));
		na.second = 1;
	}
	else
	{
		na.first = stoi(a.substr(0, (int)a.size()));
	}

	if (b.back() == '+')
	{
		nb.first = stoi(b.substr(0, (int)b.size() - 1));
		nb.second = 1;
	}
	else
	{
		nb.first = stoi(b.substr(0, (int)b.size()));
	}

	bool ans = 0;
	if (na.first != nb.first)
		ans = na.first > nb.first;
	else
		ans = na.second && !nb.second;

	cout << (ans ? "Yes" : "No") << '\n';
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