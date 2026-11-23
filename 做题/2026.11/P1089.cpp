#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back
void solve()
{
    int to_mom = 0;
    int hand = 0;
    for (int i = 1; i <= 12; i++)
    {
        int cost;
        cin >> cost;
        hand += 300;

        if (hand < cost)
        {
            cout << '-' << i;
            return;
        }

        hand -= cost;
        to_mom += (hand / 100) * 100;
        hand %= 100;
    }
    int ans = to_mom / 5 * 6 + hand;
    cout << ans;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}