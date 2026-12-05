#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 1005;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, m, g[N][N];
int dx[4] = {-1, 0, 1, 0}, dy[4] = {0, 1, 0, -1};

bool check()
{
  vector<int> cnt(2 * n * m + 5);
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
    {
      for (int k = 0; k < 4; k++)
      {
        int tx = i + dx[k], ty = j + dy[k];
        if (tx >= 1 && tx <= n && ty >= 1 && ty <= m)
        {
          if (++cnt[g[i][j] + g[tx][ty]] > 2)
            return false;
        }
      }
    }
  }
  return true;
}

void solve()
{
  cin >> n >> m;
  int k = 0;
  for (int i = 2; i <= n + m; i++)
  {
    for (int x = max(1, i - m); x <= min(i - 1, n); x++)
    {
      int y = i - x;
      g[x][y] = ++k;
    }
  }
  if (check())
  {
    cout << "YES" << endl;
    for (int i = 1; i <= n; i++)
    {
      for (int j = 1; j <= m; j++)
        cout << g[i][j] << ' ';
      cout << endl;
    }
  }
  else
    cout << "NO" << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--)
    solve();
}