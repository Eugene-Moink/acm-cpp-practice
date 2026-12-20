#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	string s;
	cin >> s;
	stack<char> st;
	for (char c : s)
	{
		if (c == 'a')
			st.push(c);
		else if (!st.empty() && st.top() == 'a')
			st.pop();
		else
		{
			cout << "Bad";
			return;
		}
	}

	cout << (st.empty() ? "Good" : "Bad");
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