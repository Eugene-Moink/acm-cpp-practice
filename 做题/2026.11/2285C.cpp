#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1000000007LL;

ll modpow(ll a, ll e)
{
    a %= MOD;
    ll res = 1;
    while (e > 0)
    {
        if (e & 1)
            res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

void solve()
{
    int n;
    cin >> n;

    vector<ll> a(n);
    for (ll &x : a)
        cin >> x;

    sort(a.begin(), a.end(), greater<ll>());

    int k = n;
    for (int i = 0; i + 1 < n; ++i)
    {
        if (a[i] == a[i + 1])
        {
            k = i;
            break;
        }
    }

    if (k == 0)
    {
        cout << 1 << '\n';
        return;
    }

    ll ans = a[0] % MOD;

    for (int i = 1; i < k; ++i)
    {
        ll base = (a[i] - 1) % MOD;
        ans = (ans + modpow(base, i + 1)) % MOD;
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