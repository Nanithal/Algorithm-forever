#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 2e5 + 5, inf = 1e18, mod = 998244353;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, m, T;
string s;

struct node
{
  int id, dis;
  bool operator<(const node &other) const
  {
    return dis > other.dis;
  }
};

struct edge
{
  int to, w;
};

vector<edge> h[N], g[N];
int dis[N], vis[N], cnt[N], f[N];

void dijkstra()
{
  for (int i = 1; i <= n; i++)
    vis[i] = 0, dis[i] = inf;
  priority_queue<node> heap;
  dis[T] = 0;
  cnt[T] = 1;
  heap.push({T, 0});
  while (!heap.empty())
  {
    auto t = heap.top();
    int id = t.id;
    heap.pop();
    if (vis[id])
      continue;
    vis[id] = 1;
    for (auto &p : h[id])
    {
      if (vis[p.to])
        continue;
      if (dis[id] + p.w == dis[p.to])
        cnt[p.to] = (cnt[p.to] + cnt[id]) % mod;
      if (dis[id] + p.w < dis[p.to])
      {
        cnt[p.to] = cnt[id];
        dis[p.to] = dis[id] + p.w;
        heap.push({p.to, dis[p.to]});
      }
    }
  }
}

ll fast_pow(ll a, ll b)
{
  ll res = 1;
  a %= mod;
  while (b)
  {
    if (b & 1)
      res = (res * a) % mod;
    a = (a * a) % mod;
    b >>= 1;
  }
  return res;
}

int get_inv(int x)
{
  return fast_pow(x, mod - 2);
}

int dfs(int x)
{
  if (f[x] != -1)
    return f[x];
  f[x] = 0;
  if (s[x] == '1')
  {
    int sum = 0;
    for (auto &p : g[x])
    {
      if (dis[p.to] + p.w == dis[x])
      {
        sum = (sum + cnt[p.to]) % mod;
      }
    }
    sum = get_inv(sum);
    for (auto &p : g[x])
    {
      int to = p.to, w = p.w;
      dfs(to);
      if (dis[to] + w == dis[x])
      {
        int res = cnt[to] * sum % mod * ((f[to] + w) % mod) % mod;
        f[x] = (f[x] + res) % mod;
      }
    }
  }
  else
  {
    int inv = get_inv(g[x].size());
    for (auto &p : g[x])
    {
      int to = p.to, w = p.w;
      dfs(to);
      int res = inv * ((f[to] + w) % mod) % mod;
      f[x] = (f[x] + res) % mod;
    }
  }
  return f[x];
}

void solve()
{
  cin >> n >> m >> T >> s;
  s = ' ' + s;
  for (int i = 1; i <= n; i++)
    f[i] = -1;
  for (int i = 1; i <= m; i++)
  {
    int u, v, w;
    cin >> u >> v >> w;
    h[v].push_back({u, w});
    g[u].push_back({v, w});
  }
  dijkstra();
  for (int i = 1; i <= n; i++)
  {
    cout << dfs(i) << ' ';
  }
  cout << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t = 1;
  while (t--)
    solve();
}