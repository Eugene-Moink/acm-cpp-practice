#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
    int x, y, c;
    cin >> x >> y >> c;
    if (c - x >= 0)
    {
        cout << "Fine " << c - x;
    }
    else if (c - y >= 0)
    {
        cout << "Quick " << c - y;
    }
    else
        cout << "Impossible";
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