
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 5000 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

const int MODD = 80112002;

vector<vector<int>> e(N);
int in[N], on[N], dp[N];

void solve()
{
  int n, m;
  cin >> n >> m;
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    cin >> v >> u;
    e[u].push_back(v);
    on[u]++;
    in[v]++;
  }
  queue<int> q;
  for (int i = 1; i <= n; i++)
  {
    if (in[i] == 0)
    {
      q.push(i);
      dp[i] = 1;
    }
  }
  int ans = 0;
  while (!q.empty())
  {
    int now = q.front();
    q.pop();
    if (on[now] == 0)
    {
      ans = (ans + dp[now]) % MODD;
    }
    for (auto v : e[now])
    {
      dp[v] = (dp[v] + dp[now]) % MODD;
      in[v]--;
      if (in[v] == 0)
      {
        q.push(v);
      }
    }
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
    solve();
  }
  return 0;
}
