#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
vector<int> a;
void solve()
{
	int i;
	cin >> i;
	if (i == 1)
	{
		int x;
		cin >> x;
		a.push_back(x);
	}
	if (i == 2)
	{
		a.pop_back();
	}
	if (i == 3)
	{
		int x;
		cin >> x;
		cout << a[x] << '\n';
	}
	if (i == 4)
	{
		int x1, x2;
		cin >> x1 >> x2;
		a.insert(a.begin() + x1 + 1, x2);
	}
	if (i == 5)
	{
		sort(a.begin(), a.end());
	}
	if (i == 6)
	{
		sort(a.rbegin(), a.rend());
	}
	if (i == 7)
	{
		cout << a.size() << '\n';
	}
	if (i == 8)
	{
		for (int i = 0; i < a.size(); i++)
		{
			cout << a[i];
			if (i < a.size() - 1)
				cout << ' ';
		}
		cout << '\n';
	}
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