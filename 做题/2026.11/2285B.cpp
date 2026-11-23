#include <bits/stdc++.h>
using namespace std;
using ll = long long;

ll calc(ll x, ll n)
{
    ll y = n - x;
    return 1 + x * (x + 1) / 2 + y * (y + 1) / 2;
}

void solve()
{
    ll n, k;
    cin >> n >> k;
    string s;
    cin >> s;

    ll cnt0 = count(s.begin(), s.end(), '0');

    ll max_x = min(n, cnt0 + k);
    ll min_x = max(0LL, cnt0 - k);

    ll ans = max(calc(max_x, n), calc(min_x, n));

    cout << ans << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--)
        solve();
    return 0;
}