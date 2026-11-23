#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int l, m;
    cin >> l >> m;
    vector<bool> tree(l + 1, 0);
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        for (int i = u; i <= v; i++)
            tree[i] = 1;
    }

    int cnt = count(tree.begin(), tree.end(), 1);
    cout << l + 1 - cnt;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}