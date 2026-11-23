#include <bits/stdc++.h>
using namespace std;

void solve()
{
    int x, y, m;
    string s;
    cin >> x >> y >> m >> s;

    int ans = x + y;
    int cnt1 = x, cnt2 = y;

    for (int i = 0; i < m; i++)
    {
        if (s[i] == '+')
        {
            if (cnt2 > 0)
                cnt2++;
            else if (cnt1 > 0)
            {
                cnt1--;
                cnt2++;
            }
        }
        else
        {
            bool hasPlus = false;
            for (int j = i + 1; j < m; j++)
            {
                if (s[j] == '+')
                {
                    hasPlus = true;
                    break;
                }
            }

            if (cnt2 >= 2)
            {
                cnt2--;
                cnt1++;
            }
            else if (cnt2 == 1)
            {
                if (hasPlus && cnt1 > 0)
                    cnt1--;
                else
                {
                    cnt2--;
                    cnt1++;
                }
            }
            else
            {
                if (cnt1 > 0)
                    cnt1--;
            }
        }

        ans = max(ans, cnt1 + cnt2);
        if (cnt1 + cnt2 == 0)
            break;
    }

    cout << ans << '\n';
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