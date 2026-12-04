#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll dp[6005][6005];
const ll INF = 1e18;
void solve()
{
    int n;
    cin >> n;

    vector<ll> L(n + 1), P(n + 1);
    for (int i = 1; i <= n; i++)
    {
        cin >> L[i] >> P[i];
    }

    for (int i = 0; i <= n; i++)
    {
        for (int j = 0; j <= n + 1; j++)
        {
            dp[i][j] = INF;
        }
    }

    dp[0][1] = 0;
    for (int i = 1; i < n; i++)
    {
        for (int j = 1; j <= i + 1; j++)
        {
            if (dp[i - 1][j] != INF)
            {
                dp[i][j] = min(dp[i][j], dp[i - 1][j]);
            }
            if (j > 1 && (j - 1) >= L[i] && dp[i - 1][j - 1] != INF)
            {
                dp[i][j] = min(dp[i][j], dp[i - 1][j - 1] + P[i]);
            }
        }
    }

    ll ans = INF;
    for (int j = 1; j <= n; j++)
    {
        if (dp[n - 1][j] == INF)
            continue;

        if (j >= L[n])
        {
            ans = min(ans, dp[n - 1][j] + P[n]);
        }
    }

    if (ans == INF)
        cout << -1 << "\n";
    else
        cout << ans << "\n";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}