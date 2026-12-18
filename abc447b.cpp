#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	string s;
	cin >> s;
	map<char, int> cnt;
	for (char c : s)
		cnt[c]++;

	int max_cnt = 0;

	for (auto p : cnt)
	{
		max_cnt = max(max_cnt, p.second);
	}

	vector<char> t;
	for (auto p : cnt)
	{
		if (p.second == max_cnt)
			t.push_back(p.first);
	}

	string ns = "";
	for (char c : s)
	{
		bool ok = 1;
		for (char x : t)
		{
			if (x == c)
				ok = 0;
		}
		if (ok)
			ns += c;
	}
	cout << ns;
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