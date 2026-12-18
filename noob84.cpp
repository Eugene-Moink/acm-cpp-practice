#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
void solve()
{
	stack<char> st;
	string s;
	cin >> s;
	for (char c : s)
	{
		if (c == '(' || c == '[')
			st.push(c);
		if (c == ')' || c == ']')
		{
			if (st.empty())
			{
				cout << "false";
				return;
			}
			if (!st.empty())
			{
				if ((st.top() == '(' && c == ')') || (st.top() == '[' && c == ']'))
					st.pop();
			}
			else
			{
				cout << "false";
				return;
			}
		}
	}
	cout << (st.empty() ? "true" : "false");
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