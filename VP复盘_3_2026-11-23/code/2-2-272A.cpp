#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int n;
    cin >> n;
    int sum = 0;
    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        sum += val;
    }

    int ans = 0;
    for (int i = 1; i <= 5; i++)
    {
        int s = sum + i;
        if ((s - 1) % (n + 1) != 0)
            ans++;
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