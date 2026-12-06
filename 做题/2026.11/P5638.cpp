#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
    int n, k;
    cin >> n >> k;
    vector<ll> a(n - 1);
    for (ll &x : a)
        cin >> x;

    vector<ll> pref(n, 0);
    for (int i = 1; i <= n - 1; i++)
        pref[i] = pref[i - 1] + a[i - 1];

    ll total = pref[n - 1];
    ll best = 0;

    for (int r = k; r <= n - 1; r++)
        best = max(best, pref[r] - pref[r - k]);

    if (k >= n - 1)
        best = total;

    cout << total - best << '\n';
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