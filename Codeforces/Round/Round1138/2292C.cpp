
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 5;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

void solve()
{
    int n;
    string s;

    cin >> n >> s;

    if (n % 2)
    {
        cout << "NO" << endl;
        return;
    }

    bool ok = false;

    for (int i = 1; i < n; i++)
    {
        if (s[i] == s[i - 1])
        {
            ok = true;
            break;
        }
    }

    if (ok)
        cout << "YES" << endl;
    else
        cout << "NO" << endl;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t = 1;
    cin >> t;

    while (t--)
    {
        solve();
    }

    return 0;
}
