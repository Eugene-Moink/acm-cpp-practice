#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a)
        cin >> x;

    const int INF = 1e9;
    vector<int> L(n, INF), R(n, INF);

    for (int i = 1; i < n; i++)
    {
        if (a[i] != a[i - 1])
            L[i] = 1;
        else
            L[i] = L[i - 1] + 1;
    }

    for (int i = n - 2; i >= 0; i--)
    {
        if (a[i] != a[i + 1])
            R[i] = 1;
        else
            R[i] = R[i + 1] + 1;
    }

    for (int i = 0; i < n; i++)
        cout << min(L[i], R[i]) << ' ';
    cout << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}