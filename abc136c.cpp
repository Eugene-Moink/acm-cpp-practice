#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int n;
	cin >> n;
	vector<int> a(n);
	for (int &x : a)
		cin >> x;

	if (a.size() == 1)
	{
		cout << "Yes\n";
		return;
	}

	int last = a[0];
	for (int i = 1; i < n; i++)
	{
		if (a[i] - 1 >= last)
			last = a[i] - 1;
		else if (a[i] >= last)
			last = a[i];
		else
		{
			cout << "No\n";
			return;
		}
	}
	cout << "Yes\n";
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