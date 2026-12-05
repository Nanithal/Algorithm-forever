#include <bits/stdc++.h>
using namespace std;
#define pii pair<int, int>
#define int long long
#define fi first
#define se second
int n, m, k;

void solve()
{
  cin >> n >> m >> k;
  vector<int> cnt(k + 5), vis(k + 5);
  for (int i = 1; i <= n; i++)
  {
    int x;
    cin >> x;
    vis[x] = 1;
  }
  map<pii, int> mp;
  vector<pii> p;
  int ans = 0;
  for (int i = 1; i <= m; i++)
  {
    int x, y;
    cin >> x >> y;
    if (x > y)
      swap(x, y);
    if (x == y)
    {
      if (!vis[x])
        cnt[x]++;
      else
        ans++;
      continue;
    }
    if (vis[x] && vis[y])
      ans++;
    else if (vis[x] && !vis[y])
      cnt[y]++;
    else if (!vis[x] && vis[y])
      cnt[x]++;
    else if (!vis[x] && !vis[y])
    {
      p.push_back({x, y});
      mp[{x, y}]++;
    }
  }
  int add = 0;
  for (auto &t : p)
  {
    add = max(add, cnt[t.fi] + cnt[t.se] + mp[t]);
  }
  sort(cnt.begin() + 1, cnt.begin() + k + 1, greater<int>());
  add = max(add, cnt[1] + cnt[2]);
  ans += add;
  cout << ans << endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}
