#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

int add(int a, int b)
{
	return (ll)(a + b);
}

void solve()
{
	int a, b;
	char c;
	cin >> a >> c >> b;
	cout << add(a, b) << '\n';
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