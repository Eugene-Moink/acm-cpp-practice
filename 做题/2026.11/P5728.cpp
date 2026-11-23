#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back

struct student
{
    int ch, ma, en, total;
};

void solve()
{
    int n;
    cin >> n;
    vector<student> a(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i].ch >> a[i].ma >> a[i].en;
        a[i].total = a[i].ch + a[i].en + a[i].ma;
    }

    int ans = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = i; j < n; j++)
        {
            if (i == j)
                continue;

            int ma = abs(a[i].ma - a[j].ma);
            int ch = abs(a[i].ch - a[j].ch);
            int en = abs(a[i].en - a[j].en);
            int total = abs(a[i].total - a[j].total);
            if (ma <= 5 && ch <= 5 && en <= 5 && total <= 10)
                ans++;
        }
    }
    cout << ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}