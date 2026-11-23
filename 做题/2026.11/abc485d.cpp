#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    string s;
    cin >> s;

    vector<array<int, 3>> pref(n + 1);
    pref[0] = {0, 0, 0};
    for (int i = 1; i <= n; i++)
    {
        pref[i] = pref[i - 1];
        pref[i][s[i - 1] - 'A']++;
    }

    auto ok = [&](int l, int r)
    {
        if (l > r)
            return false;
        return pref[r][0] - pref[l - 1][0] > 0 && pref[r][1] - pref[l - 1][1] > 0 && pref[r][2] - pref[l - 1][2] > 0;
    };

    int hi = 0;
    for (int j = n - 1; j >= 1; j--)
    {
        if (ok(j + 1, n))
        {
            hi = j;
            break;
        }
    }

    ll ans = 0;
    int lo = 1;
    for (int i = 1; i <= n - 2; i++)
    {
        if (!ok(1, i))
            continue;

        lo = max(lo, i + 1);
        while (lo < n && !ok(i + 1, lo))
            lo++;

        if (lo <= hi)
            ans += hi - lo + 1;
    }

    cout << ans << '\n';
    return 0;
}