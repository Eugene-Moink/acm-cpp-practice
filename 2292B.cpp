#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
#define pb push_back
void solve()
{
    ll n, k, p;
    cin >> n >> k >> p;
    vector<ll> val(n);
    for (ll &x : val)
        cin >> x;

    sort(val.begin(), val.end());
    ll ans = 0;
    int i = 0;
    for (; i + k <= n; i += k)
    {
        ll sum = 0;
        for (int j = i; j < i + k; j++)
            sum += val[j];
        if (sum < p)
            ans += p;
        else
            break;
    }
    for (; i < n; i++)
        ans += val[i];
    cout << ans << '\n';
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