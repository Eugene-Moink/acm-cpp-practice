#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;

void solve()
{
	int n;
	string s;
	cin >> n >> s;

	int cnt1 = count(s.begin(), s.end(), '1');
	int cur = count(s.begin(), s.begin() + cnt1, '1');
	int max1 = cur;

	for (int l = 1; l + cnt1 <= n; ++l)
	{
		int r = l + cnt1 - 1;
		if (s[l - 1] == '1')
			cur--;
		if (s[r] == '1')
			cur++;
		max1 = max(max1, cur);
	}

	cout << cnt1 - max1 << "\n";
}

int main()
{
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}