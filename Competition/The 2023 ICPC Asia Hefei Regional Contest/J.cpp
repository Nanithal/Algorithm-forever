#include <bits/stdc++.h>
using namespace std;
#define endl '\n' // 交互题删掉这个
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 1e6 + 5, inf = 1e18;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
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

vector<edge> h[N];
int dis1[N], dis2[N], vis[N], n, m;

void dijkstra()
{
  for (int i = 1; i <= n; i++)
    vis[i] = 0, dis1[i] = inf;
  priority_queue<node> heap;
  dis1[1] = 0;
  heap.push({1, 0});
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
      if (max(dis1[id], p.w) < dis1[p.to])
      {
        dis1[p.to] = max(dis1[id], p.w);
        heap.push({p.to, dis1[p.to]});
      }
    }
  }
  for (int i = 1; i <= n; i++)
    vis[i] = 0, dis2[i] = inf;
  dis2[n] = 0;
  heap.push({n, 0});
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
      if (max(dis2[id], p.w) < dis2[p.to])
      {
        dis2[p.to] = max(dis2[id], p.w);
        heap.push({p.to, dis2[p.to]});
      }
    }
  }
}

void solve()
{
  cin >> n >> m;
  for (int i = 1; i <= m; i++)
  {
    int u, v, w;
    cin >> u >> v >> w;
    h[u].push_back({v, w});
    h[v].push_back({u, w});
  }
  dijkstra();
  int ans = inf;
  for (int u = 1; u <= n; u++)
  {
    for (auto &p : h[u])
    {
      int v = p.to, w = p.w;
      if (w < max(dis1[u], dis2[v]))
        continue;
      ans = min(ans, w + max(dis1[u], dis2[v]));
    }
  }
  cout << ans << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr); // 交互题注释掉这个和上面的#define endl '\n'
  int t = 1;
  while (t--)
    solve();
}