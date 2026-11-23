#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back

void solve()
{
    int n, m;
    cin >> n >> m;

    vector<string> s(n);
    for (int i = 0; i < n; i++)
        cin >> s[i];

    for (int i = 0; i < n; i++)
    {
        bool allx = true;
        for (int j = 0; j < m; j++)
        {
            if (s[i][j] == 'o')
                allx = false;
        }
        if (allx)
        {
            cout << "Faucet " << i + 1 << '\n';
            return;
        }
    }

    for (int j = 0; j < m; j++)
    {
        bool allx = true;
        for (int i = 0; i < n; i++)
        {
            if (s[i][j] == 'o')
                allx = false;
        }
        if (allx)
        {
            cout << "Drain " << j + 1 << '\n';
            return;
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