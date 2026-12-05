#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
const int N = 2e5 + 5;
int n, m, dep[N], vis[N], a[N];
vector<int> h[N];
vector<pii> g[N];

void dfs(int u, int fa)
{
  dep[u] = dep[fa] + 1;
  for (auto &v : h[u])
  {
    if (v == fa)
      continue;
    dfs(v, u);
  }
}

void dfs_h(int u)
{
  for (auto &t : g[u])
  {
    int id = t.se;
    if (!vis[id])
    {
      h[u].push_back(id);
      h[id].push_back(u);
      vis[id] = 1;
      dfs_h(id);
    }
  }
}

void solve()
{
  cin >> n >> m;
  dep[0] = -1;
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= n; i++)
  {
    int d;
    cin >> d;
    while (d--)
    {
      int j;
      cin >> j;
      g[i].push_back({a[j], j});
    }
  }
  int root = 0;
  for (int i = 1; i <= n; i++)
  {
    if (!a[i])
      root = i;
    sort(g[i].begin(), g[i].end());
  }
  if (!root)
  {
    cout << -1 << endl;
    return;
  }
  vis[root] = 1;
  for (auto &t : g[root])
  {
    int id = t.se;
    if (!vis[id])
    {
      h[root].push_back(id);
      h[id].push_back(root);
      vis[id] = 1;
      dfs_h(id);
    }
  }
  dfs(root, 0);
  for (int i = 1; i <= n; i++)
  {
    if (dep[i] != a[i])
    {
      cout << -1 << endl;
      return;
    }
  }
  cout << root << endl;
  for (int i = 1; i <= n; i++)
  {
    for (auto &t : g[i])
      cout << t.se << ' ';
    cout << endl;
  }
}

signed main()
{
  int t = 1;
  // cin>>t;
  while (t--)
    solve();
}