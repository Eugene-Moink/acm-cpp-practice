#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n);
    for (int i = 0; i < n; i++)
        cin >> a[i];

    while (m--)
    {
        int q;
        cin >> q;
        auto it = lower_bound(a.begin(), a.end(), q);
        if (it != a.end() && *it == q)
        {
            cout << (it - a.begin() + 1) << ' ';
        }
        else
        {
            cout << -1 << ' ';
        }
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}