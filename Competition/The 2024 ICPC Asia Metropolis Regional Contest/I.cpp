#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 998244353;
int n, k;

void solve()
{
  cin >> n >> k;
  vector<int> p(n + 5);
  for (int i = 1; i <= n; i++)
    cin >> p[i];
  sort(p.begin() + 1, p.begin() + n + 1, greater<int>());
  int m = n;
  for (int i = 1; i <= n; i++)
  {
    if (p[i] == 0)
    {
      m = i - 1;
      break;
    }
    p[i] %= mod;
  }
  if (m == 0)
  {
    cout << 0 << endl;
    return;
  }
  if (m < k)
  {
    cout << p[1] << endl;
    return;
  }
  int ans = 1;
  for (int i = 1; i <= k; i++)
    ans = (ans * p[i]) % mod;
  for (int i = k + 1; i + k - 2 <= m; i++)
  {
    int j = i;
    while (j <= i + k - 2)
      ans = (ans * p[j]) % mod, j++;
    i = j - 1;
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