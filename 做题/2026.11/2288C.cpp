#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back

void solve()
{
    int n;
    ll x;
    cin >> n >> x;

    vector<ll> a(n);
    for (ll &val : a)
    {
        cin >> val;
        val = (val + x - 1) / x;
    }

    sort(a.begin(), a.end());

    ll ans = 0;
    for (int i = 0; i < n - 1; ++i)
    {
        ans = max(ans, a[i] - (i + 1));
    }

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