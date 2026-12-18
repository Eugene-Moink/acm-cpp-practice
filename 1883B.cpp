#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	int n, k;
	cin >> n >> k;
	string s;
	cin >> s;
	map<int, int> cnt;
	for (char c : s)
	{
		cnt[c - 'a']++;
	}
	int cnt1 = 0, even = 0;
	for (auto p : cnt)
	{
		if (p.second & 1)
			cnt1++;
		else
			even++;
	}
	if (cnt1 - k <= 1)
		cout << "YES\n";
	else
		cout << "NO\n";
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