#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
const int N = 1e5 + 5;
int n, m, indeg[N], a[N], len[N];
vector<int> g[N];
int ans[N];

void topo()
{
  priority_queue<int> qu;
  for (int i = 1; i <= n; i++)
  {
    if (!indeg[i])
      qu.push(i);
  }
  int idx = 0;
  while (qu.size())
  {
    int u = qu.top();
    ans[++idx] = u;
    qu.pop();
    for (auto &v : g[u])
    {
      if (--indeg[v] == 0)
        qu.push(v);
    }
  }
}

void solve()
{
  cin >> n >> m;
  for (int i = 1; i <= n; i++)
    g[i].clear(), indeg[i] = 0;
  for (int i = 1; i <= m; i++)
    a[i] = 0;
  vector<vector<int>> act(n + 5);
  for (int i = 1; i <= n; i++)
  {
    cin >> len[i];
    act[i].resize(len[i] + 5);
    for (int j = 1; j <= len[i]; j++)
      cin >> act[i][j], a[act[i][j]] = i;
  }
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= len[i]; j++)
    {
      int x = a[act[i][j]];
      if (x != i)
      {
        indeg[x]++;
        g[i].push_back(x);
      }
    }
  }
  topo();
  bool ok = false;
  for (int i = 1; i <= n; i++)
  {
    if (ans[i] != i)
      ok = true;
  }
  if (ok)
  {
    cout << "Yes" << endl;
    for (int i = 1; i <= n; i++)
      cout << ans[i] << ' ';
    cout << endl;
  }
  else
    cout << "No" << endl;
}

signed main()
{
  int t = 1;
  cin >> t;
  while (t--)
    solve();
}