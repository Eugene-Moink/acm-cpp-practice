#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string a, b;
    if (!(cin >> a >> b)) return 0;

    static const set<string> provincial = {
        "fu quan", "an shun", "zhi jin", "si nan", "an long",
        "da fang", "pu ding", "li ping", "shi qian", "zhen feng",
    };

    cout << (provincial.count(a + " " + b) ? "Yes" : "No") << '\n';
    return 0;
}
