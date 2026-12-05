#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef long long ll;
int n;

void solve()
{
  cin >> n;
  vector<int> v(n + 5, 1);
  for (int i = 1; i <= n; i++)
    v[i] = v[i - 1] * 3;
  int m = v[n] + 5;
  vector<int> f(m), a((1LL << n) + 5), vis(m);
  for (int i = 1; i <= n; i++)
    v[i] = v[i - 1] * 3;
  for (int i = 0; i < (1LL << n); i++)
  {
    int val = 0;
    cin >> a[i];
    for (int j = 0; j < n; j++)
    {
      if ((i >> j) & 1)
        val += v[j] * 2;
      else
        val += v[j];
    }
    f[val] = a[i], vis[val] = 1;
  }
  int ans = 0;
  for (int i = v[n] - 1; i >= 0; i--)
  {
    if (vis[i])
    {
      ans ^= f[i];
      continue;
    }
    int x = i, y = 0;
    while (x)
    {
      if (x % 3 == 0)
        break;
      x /= 3, y++;
    }
    f[i] = f[i + v[y]] + f[i + 2 * v[y]];
    ans ^= f[i];
  }
  cout << ans << endl;
}

signed main()
{
  int t = 1;
  // cin>>t;
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  while (t--)
    solve();
}
