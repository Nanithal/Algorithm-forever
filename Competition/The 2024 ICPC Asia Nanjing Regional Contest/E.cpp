#include <bits/stdc++.h>
using namespace std;
#define int long long

int n, k;
string s;

void solve()
{
  cin >> n >> k >> s;
  s = ' ' + s + s;
  if (n < 7)
  {
    cout << 0 << endl;
    return;
  }
  k = min(k, n);
  int res = 0, ans = 0;
  for (int i = 1; i <= n - 6; i++)
  {
    if (s.substr(i, 7) == "nanjing")
      res++;
  }
  ans = res;
  for (int i = 2; i <= k + 1; i++)
  {
    res -= (s.substr(i - 1, 7) == "nanjing");
    res += (s.substr(i + n - 7, 7) == "nanjing");
    ans = max(ans, res);
  }
  cout << ans << endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}
