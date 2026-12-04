#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
    int n;
    cin >> n;
    ull mx0 = 0, my0 = 0;
    ull mx1 = ULLONG_MAX, my1 = ULLONG_MAX;
    while (n--)
    {
        ull x0, y0, x1, y1;
        cin >> x0 >> y0 >> x1 >> y1;
        mx0 = max(mx0, x0);
        my0 = max(my0, y0);
        mx1 = min(mx1, x1);
        my1 = min(my1, y1);
    }

    ull dx = mx0 > mx1 ? mx0 - mx1 : 0;
    ull dy = my0 > my1 ? my0 - my1 : 0;

    ull ans = max(dx, dy);
    cout << ans;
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