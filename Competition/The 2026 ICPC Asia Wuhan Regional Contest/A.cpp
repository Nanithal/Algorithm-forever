#include <bits/stdc++.h>
using namespace std;
const string s1 = "yeshenle", s2 = "zaoshanghao";

int n;

void solve()
{
  cin >> n;
  vector<string> s(n + 5);
  for (int i = 1; i <= n; i++)
    cin >> s[i];
  int ans = 1, idx = 1;
  while (idx <= n)
  {
    bool flag = false;
    while (idx <= n && s[idx] != s1)
    {
      if (s[idx] == s2)
        flag = true;
      idx++;
    }
    if (flag && s[idx] == s1)
      ans++;
    idx++;
  }
  cout << ans << endl;
}

signed main()
{
  int t = 1;
  // cin>>t;
  while (t--)
    solve();
}