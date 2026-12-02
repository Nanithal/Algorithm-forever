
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

int dx[8] = {0, 0, 1, 1, 1, -1, -1, -1};
int dy[8] = {1, -1, 0, -1, 1, 0, -1, 1};

bool vis[1001][1001];
void solve()
{
  int h, w;
  cin >> h >> w;
  string s[h + 1];
  for (int i = 1; i <= h; i++)
  {
    cin >> s[i];
  }

  auto bfs = [&](int y, int x) -> void
  {
    queue<pair<int, int>> q;
    q.push({y, x});
    vis[y][x] = true;
    while (!q.empty())
    {
      auto now = q.front();
      q.pop();
      int cy = now.first;
      int cx = now.second;

      for (int i = 0; i < 8; i++)
      {
        int ny = cy + dy[i];
        int nx = cx + dx[i];

        if (ny >= 1 && ny <= h && nx >= 0 && nx < w && s[ny][nx] == '#' &&
            vis[ny][nx] == false)
        {
          vis[ny][nx] = true;
          q.push({ny, nx});
        }
      }
    }
  };
  int ans = 0;
  for (int i = 1; i <= h; i++)
  {
    for (int j = 0; j < w; j++)
    {
      if (s[i][j] == '#' && !vis[i][j])
      {
        ans++;
        bfs(i, j);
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
