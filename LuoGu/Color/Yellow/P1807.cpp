// https://www.luogu.com.cn/problem/P1807

#include <bits/stdc++.h>
#include <cstring>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 1505;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

struct node
{
  int to;
  ll w;
};

void solve()
{
  int n, m;
  cin >> n >> m;
  vector<int> in(n + 1);
  vector<vector<node>> on(n + 1);
  vector<ll> dp(n + 1, -INFF);
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    ll w;
    cin >> u >> v >> w;
    in[v]++;
    on[u].push_back({v, w});
  }
  queue<int> q;
  dp[1] = 0;
  for (int i = 1; i <= n; i++)
  {
    if (in[i] == 0)
      q.push(i);
  }
  while (!q.empty())
  {
    int now = q.front();
    q.pop();
    for (auto p : on[now])
    {
      if (dp[now] != -INFF)
        dp[p.to] = max(dp[p.to], dp[now] + p.w);

      in[p.to]--;
      if (in[p.to] == 0)
        q.push(p.to);
    }
  }
  if (dp[n] == -INFF)
  {
    cout << -1 << endl;
    return;
  }
  cout << dp[n] << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  int t = 1;
  // cin >> t;
  while (t--)
  {
    solve();
  }
  return 0;
}
