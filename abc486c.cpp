#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
    int n, k;
    string s;
    cin >> n >> k >> s;
    vector<vector<char>> num(k);
    for (int i = 0; i < (int)s.size(); i++)
    {
        num[i % k].pb(s[i]);
    }

    int ans = 0;

    for (int i = 0; i < k; i++)
    {
        bool find_o = 0;
        for (char c : num[i])
        {
            if (c == 'o' && !find_o)
                ans++;

            find_o = (c == 'o');
        }
    }
    cout << ans << '\n';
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