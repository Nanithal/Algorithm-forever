#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
const int N = 3e5 + 5;
vector<int> h[N];
int n, m, vis[N], p[N], f[N];
vector<pii> ans;

void dfs(int u, int idx, int fa)
{
  if (u == 0)
    return;
  vis[u] = 1, f[u] = fa;
  if (idx == n)
    return;
  int nxt = p[idx + 1];
  bool have = false;
  int cnt = 0;
  for (auto &v : h[u])
  {
    if (vis[v])
      continue;
    ++cnt;
    if (v == nxt)
      have = true;
  }
  if (!cnt)
  {
    dfs(fa, idx, f[fa]);
    return;
  }
  else if (!have)
    ans.push_back({u, nxt});
  dfs(nxt, idx + 1, u);
}

void solve()
{
  cin >> n >> m;
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    cin >> u >> v;
    h[u].push_back(v);
    h[v].push_back(u);
  }
  for (int i = 1; i <= n; i++)
    cin >> p[i];
  for (int i = 1; i <= n; i++)
  {
    if (vis[p[i]])
      continue;
    dfs(p[i], i, 0);
  }
  cout << ans.size() << endl;
  for (auto &p : ans)
    cout << p.fi << ' ' << p.se << endl;
}

signed main()
{
  int t = 1;
  while (t--)
    solve();
}