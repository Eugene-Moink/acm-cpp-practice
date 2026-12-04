#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
    int n, m;
    cin >> n >> m;

    set<int> a;
    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        a.insert(val);
    }

    for (int i = 0; i < m; i++)
    {
        int x, y;
        cin >> x >> y;
        a.erase(x);
        a.insert(y);
    }

    for (int i : a)
        cout << i << ' ';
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