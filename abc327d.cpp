
#include <bits/stdc++.h>
#include <cstring>
#include <functional>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

vector<vector<int>> e(N);

int a[N], b[N], color[N];

void solve()
{
  int n, m;
  cin >> n >> m;

  vector<bool> vis(n + 1);

  for (int i = 1; i <= m; i++)
    cin >> a[i];
  for (int i = 1; i <= m; i++)
    cin >> b[i];
  for (int i = 1; i <= m; i++)
  {
    e[a[i]].push_back(b[i]);
    e[b[i]].push_back(a[i]);
  }

  memset(color, -1, sizeof(color));

  for (int i = 1; i <= n; i++)
  {
    if (color[i] != -1)
      continue;
    queue<int> q;
    q.push(i);
    color[i] = 0;
    while (!q.empty())
    {
      int now = q.front();
      q.pop();
      for (auto p : e[now])
      {
        if (color[p] == -1)
        {
          color[p] = color[now] ^ 1;
          q.push(p);
        }
        else if (color[p] == color[now])
        {
          cout << "No\n";
          return;
        }
      }
    }
  }
  cout << "Yes\n";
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
