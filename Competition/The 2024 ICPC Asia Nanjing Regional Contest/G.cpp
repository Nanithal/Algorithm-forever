#include <bits/stdc++.h>
using namespace std;
#define pii pair<int, int>
#define int long long
#define fi first
#define se second
const int N = 1e5 + 5;
vector<int> h[N], g[N];
int n, vis[N], center, sz[N], m;

void build()
{
  for (int i = 1; i <= n; i++)
    h[i].clear();
  for (int i = 1; i <= n; i++)
  {
    if (vis[i])
      continue;
    for (auto &v : g[i])
    {
      if (!vis[v])
        h[i].push_back(v);
    }
  }
}

int query(int u, int v)
{
  int res;
  cout << "? " << u << ' ' << v << endl;
  cin >> res;
  return res;
}

void dfs(int u, int fa)
{
  sz[u] = 1;
  int maxsub = 0;
  for (auto &v : h[u])
  {
    if (v == fa)
      continue;
    dfs(v, u);
    sz[u] += sz[v];
    maxsub = max(maxsub, sz[v]);
  }
  maxsub = max(maxsub, m - sz[u]);
  if (maxsub <= m / 2)
    center = u;
}

void erase(int u, int fa)
{
  vis[u] = 1, m--;
  for (auto &v : h[u])
  {
    if (v == fa)
      continue;
    erase(v, u);
  }
}

void solve()
{
  cin >> n;
  m = n;
  for (int i = 1; i <= n; i++)
    g[i].clear(), vis[i] = 0;
  for (int i = 1; i <= n; i++)
  {
    int u, v;
    cin >> u >> v;
    if (u)
      g[i].push_back(u), g[u].push_back(i);
    if (v)
      g[i].push_back(v), g[v].push_back(i);
  }
  while (1)
  {
    build();
    int root = 1;
    while (vis[root])
      root++;
    dfs(root, 0);
    if (h[center].size() == 0)
    {
      cout << "! " << center << endl;
      return;
    }
    else if (h[center].size() == 1)
    {
      int u = center, v = h[center][0];
      int op = query(u, v);
      if (op == 0)
        cout << "! " << u << endl;
      else if (op == 2)
        cout << "! " << v << endl;
      return;
    }
    else if (h[center].size() == 2)
    {
      int u = h[center][0], v = h[center][1];
      int op = query(u, v);
      if (op == 0)
      {
        erase(center, u);
      }
      else if (op == 1)
      {
        cout << "! " << center << endl;
        return;
      }
      else
      {
        erase(center, v);
      }
    }
    else
    {
      root = center;
      dfs(root, 0);
      vector<pii> tmp = {{sz[h[root][0]], h[root][0]},
                         {sz[h[root][1]], h[root][1]},
                         {sz[h[root][2]], h[root][2]}};
      sort(tmp.begin(), tmp.end(), greater<pii>());
      int u = tmp[0].se, v = tmp[1].se, w = tmp[2].se;
      int op = query(u, v);
      if (op == 0)
      {
        erase(root, u);
      }
      else if (op == 1)
      {
        erase(u, root);
        erase(v, root);
      }
      else
      {
        erase(root, v);
      }
    }
  }
}

signed main()
{
  int t = 1;
  cin >> t;
  while (t--)
    solve();
}
