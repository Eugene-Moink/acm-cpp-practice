#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int x;
    cin >> x;

    for (int n = 1;; n++)
    {
        int mx = 0;

        for (int k = 0; k <= n; k++)
        {
            int a = n - k;
            if (a <= 0)
                continue;

            int s = 0;
            for (int i = 0; i < a; i++)
            {
                s += (1 + k - i);
            }

            mx = max(mx, s);
        }

        if (mx >= x)
        {
            cout << n << '\n';
            break;
        }
    }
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