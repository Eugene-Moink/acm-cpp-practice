#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
	vector<int> a(7);
	for (int &x : a)
		cin >> x;

	vector<string> flower = {"Red", "Orange", "Yellow", "Green", "Blue", "Indigo", "Violet"};

	int pos = 0, val = a[0];
	for (int i = 0; i < 7; i++)
	{
		if (a[i] > val)
		{
			pos = i;
			val = a[i];
		}
	}
	cout << flower[pos] << '\n';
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