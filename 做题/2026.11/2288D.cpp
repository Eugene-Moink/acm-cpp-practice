#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void solve()
{
    int n;
    cin >> n;

    vector<ll> a(n + 1), pref(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        pref[i] = pref[i - 1] + a[i];
    }

    auto check = [&](ll mid)
    {
        ll sum = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (pref[i] > mid || pref[n] - pref[i - 1] > mid)
            {
                sum += a[i];
                if (sum > mid)
                    return false;
            }
        }
        return true;
    };

    ll l = 0, r = pref[n];
    while (l < r)
    {
        ll mid = l + (r - l) / 2;
        if (check(mid))
            r = mid;
        else
            l = mid + 1;
    }

    cout << l << '\n';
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