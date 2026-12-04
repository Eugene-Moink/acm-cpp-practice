#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
#define pb push_back
void solve()
{
    int n, a, b;
    cin >> n >> a >> b;
    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        int t;
        cin >> t;

        if (t == 1)
        {

            if (a == 0 && b == 0)
            {
                cout << cnt << '\n';
                return;
            }

            if (a != 0)
                a--;
            else
                b--;

            cnt++;
        }
        else if (t == 2)
        {
            if (b == 0)
            {
                cout << cnt << '\n';
                return;
            }
            b--;
            cnt++;
        }
    }
    cout << cnt << '\n';
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--)
    {
        solve();
    }
    return 0;
}

/*
 *  #   #  ###  ##### #   # #   #
 *  ## ## #   #   #   ##  # #  #
 *  # # # #   #   #   # # # ###
 *  #   # #   #   #   #  ## #  #
 *  #   #  ###  ##### #   # #   #
 */