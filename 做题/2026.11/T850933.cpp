#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
    int n;
    cin >> n;
    int mid = (n + 1) / 2;

    for (int i = 1; i <= mid; i++)
    {
        int stars = n - 2 * (i - 1);
        int dots = (n - stars) / 2;

        for (int j = 1; j <= dots; j++)
            cout << '.';
        for (int k = 1; k <= stars; k++)
            cout << '*';
        for (int l = 1; l <= dots; l++)
            cout << '.';

        cout << '\n';
    }

    for (int i = mid + 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
            cout << '.';
        cout << '\n';
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}

/*
 *  #   #  ###  ##### #   # #   #
 *  ## ## #   #   #   ##  # #  #
 *  # # # #   #   #   # # # ###
 *  #   # #   #   #   #  ## #  #
 *  #   #  ###  ##### #   # #   #
 */