// https://www.luogu.com.cn/problem/P1330

#include <bits/stdc++.h>
#include <cstring>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 1e4 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

vector<vector<int>> e(N);
int color[N];

void solve()
{
  int n, m;
  cin >> n >> m;
  for (int i = 1; i <= m; i++)
  {
    int u, v;
    cin >> u >> v;
    e[u].push_back(v);
    e[v].push_back(u);
  }
  memset(color, -1, sizeof(color));
  int ans = 0;
  for (int i = 1; i <= n; i++)
  {
    if (color[i] != -1)
      continue;
    queue<int> q;
    q.push(i);
    color[i] = 0;
    int num[2] = {1, 0};
    while (!q.empty())
    {
      int now = q.front();
      q.pop();
      for (auto p : e[now])
      {
        if (color[p] == -1)
        {
          color[p] = color[now] ^ 1;
          num[color[p]]++;
          q.push(p);
        }
        else if (color[p] == color[now])
        {
          cout << "Impossible\n";
          return;
        }
      }
    }
    ans += min(num[0], num[1]);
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
