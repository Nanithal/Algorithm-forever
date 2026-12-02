
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 1e3 + 5;

int dx[4] = {0, 0, 1, -1};
int dy[4] = {1, -1, 0, 0};

bool vis[N][N];
int comp[N][N];

vector<int> value;

int h, w, k, cnt;
string s[N];

void bfs(int y, int x)
{
  queue<pair<int, int>> q;

  q.push({y, x});
  vis[y][x] = true;
  comp[y][x] = cnt;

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

      if (ny >= 1 && ny <= h && nx >= 0 && nx < w)
      {
        if (s[ny][nx] == '*')
        {
          value[cnt]++;
        }
        else if (!vis[ny][nx])
        {
          vis[ny][nx] = true;
          comp[ny][nx] = cnt;
          q.push({ny, nx});
        }
      }
    }
  }
}

void solve()
{
  cin >> h >> w >> k;

  for (int i = 1; i <= h; i++)
    cin >> s[i];

  value.assign(h * w + 1, 0);

  cnt = 0;

  for (int i = 1; i <= h; i++)
  {
    for (int j = 0; j < w; j++)
    {
      if (s[i][j] == '.' && !vis[i][j])
      {
        cnt++;
        bfs(i, j);
      }
    }
  }

  for (int i = 1; i <= k; i++)
  {
    int y, x;
    cin >> y >> x;

    cout << value[comp[y][x - 1]] << endl;
  }
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);

  int t = 1;

  while (t--)
  {
    solve();
  }

  return 0;
}
