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

    int len = n / 2;
    for (int i = 0; i < n; i++)
    {
        int diff = INT_MAX;
        int color = a[i];
        for (int j = -len; j < len; j++)
        {
            int tmp = i + j;
            if ((tmp >= 0) && (tmp < n))
            {
                if (a[i] != a[tmp])
                    diff = min(diff, abs(j));
            }
        }
        cout << diff << ' ';
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}