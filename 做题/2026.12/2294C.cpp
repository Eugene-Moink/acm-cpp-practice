#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
	int n;
	cin >> n;
	vector<int> a(n + 1);
	for (int i = 1; i <= n; i++)
		cin >> a[i];

	vector<int> pref(n + 1, 0);
	for (int i = 1; i <= n; i++)
	{
		pref[i] = pref[i - 1] + a[i];
	}

	vector<int> suf(n + 2, 0);
	for (int i = n; i >= 1; i--)
	{
		suf[i] = suf[i + 1] + a[i];
	}

	int S = pref[n];
	int T = S + 1;
	ll ans = 0;

	map<int, int> sufMap;
	for (int k = 3; k <= n; k++)
	{
		sufMap[suf[k]]++;
	}

	for (int i = 1; i <= n - 2; i++)
	{
		int A = pref[i];

		if (T == 0)
		{
			if (A == -1)
			{
				for (auto &p : sufMap)
				{
					ans += p.second;
				}
			}
			else
			{
				ans += sufMap[-1];
			}
		}
		else
		{
			int x = A + 1;
			if (x != 0 && T % x == 0)
			{
				int y = T / x;
				int C = y - 1;
				ans += sufMap[C];
			}
		}

		if (i + 2 <= n)
		{
			sufMap[suf[i + 2]]--;
			if (sufMap[suf[i + 2]] == 0)
			{
				sufMap.erase(suf[i + 2]);
			}
		}
	}

	cout << ans << '\n';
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