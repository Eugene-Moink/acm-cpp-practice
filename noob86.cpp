#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
void solve()
{
	string s;
	cin >> s;
	stack<char> st;
	char now;
	for (char c : s)
	{
		if (!st.empty())
		{
			if (now == 'o' && st.top() == 'o')
			{
				st.pop();
				st.push('O');
			}
			else if (now == 'O' && st.top == 'O')
				st.pop();
			else
				st.push(c);
		}
		else
		{
			st.push(c);
		}
	}

	for (char c : st)
	{
		cout << c;
	}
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