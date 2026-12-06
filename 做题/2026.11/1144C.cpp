#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int n;
    cin >> n;
    vector<int> a(200005, 0);
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        a[x]++;
    }
    for (int x : a)
    {
        if (x >= 3)
        {
            cout << "NO\n";
            return;
        }
    }
    cout << "YES\n";
    vector<int> z, f;
    for (int i = 0; i <= 200000; i++)
    {
        if (a[i] == 2)
        {
            z.pb(i);
            a[i]--;
        }
        if (a[i] == 1)
        {
            continue;
        }
    }

    for (int i = 200000; i >= 0; i--)
    {
        if (a[i] == 1)
            f.pb(i);
    }

    cout << z.size() << '\n';
    for (int x : z)
    {
        cout << x << ' ';
    }
    cout << '\n';
    cout << f.size() << '\n';
    for (int x : f)
    {
        cout << x << ' ';
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}