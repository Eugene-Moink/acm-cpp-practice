#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back

void solve()
{
    string s;
    cin >> s;
    vector<int> cnt(26, 0);
    for (char c : s)
    {
        cnt[c - 'a']++;
    }

    for (int x : cnt)
    {
        if (x % 2 != 0)
        {
            cout << "No";
            return;
        }
    }
    cout << "Yes";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}