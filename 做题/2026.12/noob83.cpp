#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
stack<int> st;
void solve()
{
	string s;
	cin >> s;
	if (s == "push")
	{
		int x;
		cin >> x;
		st.push(x);
	}
	if (s == "pop")
	{
		if (!st.empty())
			st.pop();
		else
			cout << "Empty\n";
	}
	if (s == "query")
	{
		if (!st.empty())
			cout << st.top() << '\n';
		else
			cout << "Empty\n";
	}
	if (s == "size")
		cout << st.size() << '\n';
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