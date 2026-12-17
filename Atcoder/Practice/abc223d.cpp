
#include <bits/stdc++.h>
#include <functional>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

vector<vector<int>> e(N);
int in[N];

void solve()
{
  int n, m;
  cin >> n >> m;
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    cin >> u >> v;
    e[u].push_back(v);
    in[v]++;
  }
  priority_queue<int, vector<int>, greater<int>> q;
  vector<int> ans;
  for (int i = 1; i <= n; i++)
  {
    if (in[i] == 0)
      q.push(i);
  }
  while (!q.empty())
  {
    int now = q.top();
    q.pop();
    ans.push_back(now);
    for (auto v : e[now])
    {
      in[v]--;
      if (in[v] == 0)
        q.push(v);
    }
  }
  if (ans.size() != n)
  {
    cout << -1 << endl;
    return;
  }
  for (auto it : ans)
    cout << it << ' ';
  cout << endl;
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
