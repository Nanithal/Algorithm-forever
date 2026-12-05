#include <bits/stdc++.h>
using namespace std;
#define int long long
const int inf = 1e18;
int n, m, p, q;
int dis[105][105][2], vis[105][105][2];

struct node
{
  int x, y, st;
};

void bfs()
{
  queue<node> qu;
  qu.push({n, m, 0});
  while (qu.size())
  {
    auto tp = qu.front();
    qu.pop();
    int x = tp.x, y = tp.y, st = tp.st;
    if (!st)
    {
      for (int dx = 0; dx <= min(x, p); dx++)
      {
        for (int dy = 0; dy <= min(y, p) && dx + dy <= p; dy++)
        {
          int xx = x - dx, yy = y - dy;
          // int x1=n-xx,y1=m-yy;
          if (yy > xx + q && xx)
            continue;
          if (vis[xx][yy][1])
            continue;
          vis[xx][yy][1] = 1;
          dis[xx][yy][1] = dis[x][y][0] + 1;
          qu.push({xx, yy, 1});
        }
      }
    }
    else
    {
      for (int dx = 0; x + dx <= n && dx <= p; dx++)
      {
        for (int dy = 0; y + dy <= m && dx + dy <= p; dy++)
        {
          int xx = x + dx, yy = y + dy;
          int x1 = n - xx, y1 = m - yy;
          if (y1 > x1 + q && x1)
            continue;
          if (vis[xx][yy][0])
            continue;
          vis[xx][yy][0] = 1;
          dis[xx][yy][0] = dis[x][y][1] + 1;
          qu.push({xx, yy, 0});
        }
      }
    }
  }
}

void solve()
{
  cin >> n >> m >> p >> q;
  for (int i = 0; i <= n; i++)
  {
    for (int j = 0; j <= m; j++)
    {
      dis[i][j][0] = dis[i][j][1] = inf;
    }
  }
  dis[n][m][0] = 0;
  vis[n][m][0] = 1;
  bfs();
  int ans = inf;
  for (int i = 0; i <= m; i++)
  {
    ans = min({ans, dis[0][i][0], dis[0][i][1]});
  }
  if (ans >= inf)
    ans = -1;
  cout << ans << endl;
}

signed main()
{
  int t = 1;
  while (t--)
    solve();
}
