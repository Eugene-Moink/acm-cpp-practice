#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define pb push_back

string rmLead(string s)
{
    int i = 0;
    while (i + 1 < (int)s.size() && s[i] == '0')
        i++;
    return s.substr(i);
}

string rmTrail(string s)
{
    int j = (int)s.size() - 1;
    while (j > 0 && s[j] == '0')
        j--;
    return s.substr(0, j + 1);
}

void solve()
{
    string s;
    cin >> s;

    bool dot = 0, fen = 0, bai = 0;
    int dot_p = 0, fen_p = 0, bai_p = 0;

    for (int i = 0; i < (int)s.size(); i++)
    {
        char c = s[i];
        if (c == '.')
        {
            dot = 1;
            dot_p = i;
        }
        else if (c == '/')
        {
            fen = 1;
            fen_p = i;
        }
        else if (c == '%')
        {
            bai = 1;
            bai_p = i;
        }
    }

    if (fen)
    {
        string up = s.substr(0, fen_p);
        string down = s.substr(fen_p + 1);
        reverse(up.begin(), up.end());
        reverse(down.begin(), down.end());
        up = rmLead(up);
        down = rmLead(down);
        cout << up << "/" << down << endl;
    }
    else if (dot)
    {
        string intPart = s.substr(0, dot_p);
        string decPart = s.substr(dot_p + 1);
        reverse(intPart.begin(), intPart.end());
        reverse(decPart.begin(), decPart.end());
        intPart = rmLead(intPart);
        decPart = rmTrail(decPart);
        cout << intPart << "." << decPart << endl;
    }
    else if (bai)
    {
        string num = s.substr(0, bai_p);
        reverse(num.begin(), num.end());
        num = rmLead(num);
        cout << num << "%" << endl;
    }
    else
    {
        reverse(s.begin(), s.end());
        s = rmLead(s);
        cout << s << endl;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}