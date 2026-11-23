#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int a, b;
    cin >> a >> b;
    if ((a < 0 && b >= 0) || (a >= 0 && b < 0))
        cout << "No\n";
    else
        cout << "Yes\n";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}