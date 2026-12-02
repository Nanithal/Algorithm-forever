
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

int dist[55][55];
int n, m, sx, sy, ex, ey;
int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

string s[55];

void init()
{
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
      dist[i][j] = -1;
  }
  dist[sy][sx] = 0;
}

void bfs(int y, int x)
{
  queue<pair<int, int>> q;
  q.push({y, x});

  while (!q.empty())
  {
    auto now = q.front();
    q.pop();
    int cy = now.first;
    int cx = now.second;

    for (int i = 0; i < 4; i++)
    {
      int ny = cy + dy[i];
      int nx = cx + dx[i];
      if (ny >= 1 && ny <= n && nx >= 1 && nx <= m && s[ny][nx] == '.' &&
          dist[ny][nx] == -1)
      {
        dist[ny][nx] = dist[cy][cx] + 1;
        q.push( {ny, nx});
      }
    }
  }
}
void solve()
{
  cin >> n >> m;
  cin >> sy >> sx >> ey >> ex;
  init();
  for (int i = 1; i <= n; i++)
  {
    cin >> s[i];
    s[i] = ' ' + s[i];
  }
  bfs(sy, sx);
  cout << dist[ey][ex] << endl;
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
