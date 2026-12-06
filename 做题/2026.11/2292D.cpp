#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
#define pb push_back
void solve()
{
    int n;
    cin >> n;
    vector<ll> x(n), y(n);
    for (ll &t : x)
        cin >> t;
    for (ll &t : y)
        cin >> t;

    ll dp0 = 0, dp1 = 0;
    for (int i = n - 1; i >= 0; i--)
    {
        ll new_dp0 = max(x[i] - y[i] + dp0, dp1);
        ll new_dp1 = min(y[i] - x[i] + dp1, dp0);

        dp0 = new_dp0;
        dp1 = new_dp1;
    }

    if (dp0 > 0)
        cout << "Sunny\n";
    else if (dp0 < 0)
        cout << "Aubrey\n";
    else
        cout << "Draw\n";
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