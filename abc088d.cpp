
#include <bits/stdc++.h>
#include <cstring>
#include <queue>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

void solve()
{
  int h, w;
  cin >> h >> w;
  string s[h + 1];
  for (int i = 1; i <= h; i++)
  {
    cin >> s[i];
  }
  int white_num = 0;
  for (int i = 1; i <= h; i++)
  {
    for (int j = 0; j < w; j++)
    {
      if (s[i][j] == '.')
        white_num++;
    }
  }

  int dist[55][55];
  memset(dist, -1, sizeof(dist));

  dist[1][0] = 0;
  auto bfs = [&]() -> void
  {
    queue<pair<int, int>> q;
    q.push({1, 0});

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

        if (ny >= 1 && ny <= h && nx >= 0 && nx < w && s[ny][nx] == '.' &&
            dist[ny][nx] == -1)
        {
          dist[ny][nx] = dist[cy][cx] + 1;
          q.push({ny, nx});
        }
      }
    }
  };
  bfs();
  if (dist[h][w - 1] == -1)
  {
    cout << -1 << endl;
    return;
  }
  cout << white_num - dist[h][w - 1] - 1 << endl;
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
