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

    int result = 0, ans = 1, tmp = a[0];
    for (int i = 1; i < n; i++)
    {
        if (a[i] > tmp)
        {
            ans++;
        }

        if (a[i] <= tmp)
        {
            ans = 1;
        }
        tmp = a[i];
        result = max(ans, result);
    }
    result = max(ans, result);
    cout << result;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}