#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	string s, t;
	cin >> s >> t;
	string ns = "", nt = "";
	vector<int> sa, ta;
	int cnt_sa = 0, cnt_ta = 0;
	for (char c : s)
	{
		if (c == 'A')
			cnt_sa++;
		if (c != 'A')
		{
			ns += c;
			sa.push_back(cnt_sa);
			cnt_sa = 0;
		}
	}
	sa.push_back(cnt_sa);

	for (char c : t)
	{
		if (c == 'A')
			cnt_ta++;
		if (c != 'A')
		{
			nt += c;
			ta.push_back(cnt_ta);
			cnt_ta = 0;
		}
	}
	ta.push_back(cnt_ta);

	if (ns == nt)
	{
		ll ans = 0;
		for (int i = 0; i < sa.size(); i++)
		{
			ans += abs(sa[i] - ta[i]);
		}
		cout << ans;
	}
	else
		cout << -1;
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