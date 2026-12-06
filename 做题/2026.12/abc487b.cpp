#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
	double A, B;
	cin >> A >> B;
	if (B >= 2 * A)
	{
		cout << -1 << '\n';
		return;
	}

	double sum = 0.0, cur = A;
	int cnt = 0;
	while (sum < B)
	{
		sum += cur;
		cur /= 2.0;
		cnt++;
	}
	cout << cnt << '\n';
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