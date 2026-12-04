#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
#define pb push_back
void solve()
{
    vector<int> num = {11, 22, 33, 44, 55, 66, 77, 88, 99, 110, 121};
    int n;
    cin >> n;
    int pos = upper_bound(num.begin(), num.end(), n) - num.begin();
    int ans = num[pos] - n;
    cout << ans;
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