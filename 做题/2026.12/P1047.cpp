#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	int l, m;
	cin >> l >> m;
	vector<int> tree(l + 5, 0);
	while (m--)
	{
		int a, b;
		cin >> a >> b;
		for (int i = a; i <= b; i++)
			tree[i] = 1;
	}

	int cnt = count(tree.begin(), tree.end(), 1);
	cout << l + 1 - cnt << '\n';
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