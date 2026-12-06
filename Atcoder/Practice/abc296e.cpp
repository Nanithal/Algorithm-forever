
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

int a[N], in[N], vis[N], dep[N], ans = 0;

void solve()
{
  int n;
  cin >> n;
  for (int i = 1; i <= n; i++)
  {
    cin >> a[i];
    in[a[i]]++;
  }
  queue<int> q;
  for (int i = 1; i <= n; i++)
  {
    if (in[i] == 0)
      q.push(i);
  }
  int ans = n;

  while (!q.empty())
  {
    int u = q.front();
    q.pop();

    ans--;

    int v = a[u];

    in[v]--;

    if (in[v] == 0)
      q.push(v);
  }

  cout << ans << endl;
}

void dfs(int u, int d)
{
  vis[u] = 1;
  dep[u] = d;

  int v = a[u];

  if (vis[v] == 0)
  {
    dfs(v, d + 1);
  }
  else if (vis[v] == 1)
  {
    // 发现环，统计环的长度
    ans += dep[u] - dep[v] + 1;
  }

  vis[u] = 2;
}

void solve1()
{
  int n;
  cin >> n;

  for (int i = 1; i <= n; i++)
    cin >> a[i];

  for (int i = 1; i <= n; i++)
  {
    if (vis[i] == 0)
      dfs(i, 1);
  }

  cout << ans << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  int t = 1;
  // cin >> t;
  while (t--)
  {
    solve1();
  }
  return 0;
}
