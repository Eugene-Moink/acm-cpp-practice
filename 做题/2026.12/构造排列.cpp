#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
	int n;
	cin >> n;
	if (n == 2)
	{
		cout << "1 2";
	}
	else
	{
		vector<int> odd, even;
		for (int i = 1; i <= n; i++)
		{
			if (i & 1)
				odd.push_back(i);
			else
				even.push_back(i);
		}
		for (int x : odd)
			cout << x << ' ';
		for (int x : even)
			cout << x << ' ';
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