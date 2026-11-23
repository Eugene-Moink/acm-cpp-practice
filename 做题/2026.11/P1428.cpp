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

    for (int i = 0; i < n; i++)
    {
        int cnt = 0;
        for (int j = i - 1; j >= 0; j--)
        {
            if (a[j] < a[i])
                cnt++;
        }
        cout << cnt << ' ';
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}