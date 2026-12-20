#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

struct stu
{
	string s;
	int c1, c2, c3;
};

void solve()
{
	int n;
	cin >> n;
	vector<stu> a(n);
	for (int i = 0; i < n; i++)
	{
		cin >> a[i].s >> a[i].c1 >> a[i].c2 >> a[i].c3;
	}

	int max_val = -1, idx = 0;
	for (int i = 0; i < n; i++)
	{
		int tmp = a[i].c1 + a[i].c2 + a[i].c3;
		if (tmp > max_val)
		{
			max_val = tmp;
			idx = i;
		}
	}
	cout << a[idx].s << ' ' << a[idx].c1 << ' ' << a[idx].c2 << ' ' << a[idx].c3;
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