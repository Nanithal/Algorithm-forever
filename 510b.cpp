
#include <bits/stdc++.h>


#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

int dy[4] = {0, 0, 1, -1};
int dx[4] = {1, -1, 0, 0};

void solve()
{
  int n, m;
  cin >> n >> m;

  vector<vector<bool>> vis(n, vector<bool>(m, false));
  vector<string> s(n);

  for (int i = 0; i < n; i++)
    cin >> s[i];

  function<bool(int, int, int, int)> dfs;

  dfs = [&](int y, int x, int fy, int fx) -> bool
  {
    vis[y][x] = true;

    for (int i = 0; i < 4; i++)
    {
      int ny = y + dy[i];
      int nx = x + dx[i];

      // 判断边界
      if (nx < 0 || nx >= m || ny < 0 || ny >= n)
        continue;

      // 必须是相同字符
      if (s[ny][nx] != s[y][x])
        continue;

      // 排除父节点
      if (nx == fx && ny == fy)
        continue;

      // 遇到已经访问过的非父节点
      if (vis[ny][nx])
        return true;

      if (dfs(ny, nx, y, x))
        return true;
    }

    return false;
  };

  for (int i = 0; i < n; i++)
  {
    for (int j = 0; j < m; j++)
    {
      if (!vis[i][j])
      {
        if (dfs(i, j, -1, -1))
        {
          cout << "Yes" << endl;
          return;
        }
      }
    }
  }

  cout << "No" << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);

  int t = 1;

  while (t--)
    solve();

  return 0;
}
