#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back

void solve()
{
    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (string &s : grid)
        cin >> s;

    for (char c = 'A'; c <= 'Z'; c++)
    {
        for (int col = 0; col < m; col++)
        {
            for (int row = n - 1; row >= 0; row--)
            {
                if (grid[row][col] == c)
                    cout << row + 1 << ',' << col + 1 << '\n';
            }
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

/*
 *  #   #  ###  ##### #   # #   #
 *  ## ## #   #   #   ##  # #  #
 *  # # # #   #   #   # # # ###
 *  #   # #   #   #   #  ## #  #
 *  #   #  ###  ##### #   # #   #
 */