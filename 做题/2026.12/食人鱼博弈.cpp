#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int R, B;
	cin >> R >> B;

	int k = (R + B - 1) / 2;
	if (k & 1)
		cout << (R & 1 ? "Blue" : "Red");
	else
		cout << (R & 1 ? "Red" : "Blue");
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