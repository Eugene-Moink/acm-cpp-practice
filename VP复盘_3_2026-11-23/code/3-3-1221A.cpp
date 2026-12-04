#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int n;
    cin >> n;
    vector<int> cnt(12, 0);
    for (int i = 0; i < n; i++)
    {
        ll x;
        cin >> x;
        int cnt_2 = 0;
        while (x != 1)
        {
            x = x >> 1;
            cnt_2++;
        }
        if (cnt_2 > 11)
            continue;
        else
        {
            cnt[cnt_2]++;
        }
    }
    for (int i = 0; i < 11; i++)
    {
        int tmp = cnt[i] / 2;
        cnt[i + 1] += tmp;
    }
    if (cnt[11] >= 1)
        cout << "YES\n";
    else
        cout << "NO\n";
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