
#include <bits/stdc++.h>
#include <cstring>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 1e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

vector<vector<int>> sa(N);
int parent[N];

void bfs()
{
  queue<int> q;
  q.push(1);
  parent[1] = 0;

  // BFS
  while (!q.empty())
  {
    int u = q.front();
    q.pop();

    for (auto v : sa[u])
    {
      if (parent[v] == -1)
      {
        parent[v] = u;
        q.push(v);
      }
    }
  }
}

void solve()
{
  int n, m;
  cin >> n >> m;
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    cin >> u >> v;

    sa[u].push_back(v);
    sa[v].push_back(u);
  }
  memset(parent, -1, sizeof(parent));

  bfs();
  for (int i = 2; i <= n; i++)
  {
    if (parent[i] == -1)
    {
      cout << "No" << endl;
      return;
    }
  }
  cout << "Yes" << endl;

  for (int i = 2; i <= n; i++)
    cout << parent[i] << endl;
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
