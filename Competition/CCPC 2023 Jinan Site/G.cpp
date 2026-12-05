#include <bits/stdc++.h>
using namespace std;
#define int long long
const int mod = 1e9 + 7, N = 1e6 + 5;
vector<int> h[N], row[N];
int n, m, p[N], belong[N], idx, st[N], vis[N];
bool ok = true;

int find(int x)
{
  if (x != p[x])
    p[x] = find(p[x]);
  return p[x];
}

void init()
{
  idx = 0;
  ok = true;
  for (int i = 1; i <= n; i++)
    h[i].clear(), p[i] = i, belong[i] = 0, vis[i] = 0;
  for (int i = 1; i <= m; i++)
    row[i].clear();
}

void dfs(int u)
{
  for (auto &v : h[u])
  {
    if (vis[v] && st[v] == st[u])
    {
      ok = false;
      return;
    }
    if (!vis[v])
    {
      vis[v] = 1;
      st[v] = !st[u];
      dfs(v);
    }
    if (!ok)
      return;
  }
}

void solve()
{
  cin >> n >> m;
  init();
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
    {
      char ch;
      cin >> ch;
      if (ch == '1')
        row[j].push_back(i);
    }
  }
  for (int i = 1; i <= m; i++)
  {
    if (row[i].size() > 2)
    {
      cout << 0 << endl;
      return;
    }
  }
  for (int i = 1; i <= m; i++)
  {
    int j = m - i + 1;
    for (auto &u : row[i])
    {
      for (auto &v : row[j])
      {
        int pu = find(u), pv = find(v);
        if (pu != pv)
          p[pu] = pv;
      }
    }
  }
  for (int i = 1; i <= n; i++)
  {
    if (find(i) == i)
      belong[i] = ++idx;
  }
  for (int i = 1; i <= n; i++)
  {
    int pi = find(i);
    belong[i] = belong[pi];
  }
  for (int i = 1; i <= m; i++)
  {
    if (row[i].size() == 2)
    {
      int u = belong[row[i][0]], v = belong[row[i][1]];
      h[u].push_back(v);
      h[v].push_back(u);
    }
  }
  int ans = 1;
  for (int i = 1; i <= idx; i++)
  {
    if (vis[i])
      continue;
    vis[i] = 1, st[i] = 1;
    dfs(i);
    if (ok)
      ans = (ans * 2) % mod;
    else
    {
      cout << 0 << endl;
      return;
    }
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
