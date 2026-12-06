#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int n;
    cin >> n;
    vector<string> a;
    while (n--)
    {
        string s;
        double tem;
        int t;
        cin >> s >> tem >> t;
        if (tem >= 37.5 && t == 1)
            a.pb(s);
    }

    for (string s : a)
        cout << s << '\n';
    cout << a.size();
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