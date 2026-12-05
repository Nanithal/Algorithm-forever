#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int mod = 1e9 + 7, N = 305;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}

int n, q, k, f[N][N][N][3], pre[N][N][N];
string s;

void solve()
{
  cin >> n >> q >> s;
  s = ' ' + s + ' ';
  string ch = "abc";
  int A = 0, B = 0, C = 0;
  for (int i = 1; i <= n; i++)
    A += (s[i] == 'a'), B += (s[i] == 'b'), C += (s[i] == 'c');
  if (s[1] == '?')
    f[1][1][0][0] = f[1][0][1][1] = f[1][0][0][2] = 1;
  else if (s[1] == 'a')
    f[1][1][0][0] = 1;
  else if (s[1] == 'b')
    f[1][0][1][1] = 1;
  else if (s[1] == 'c')
    f[1][0][0][2] = 1;
  for (int i = 2; i <= n; i++)
  {
    for (int j = 0; j <= n; j++)
    {
      for (int k = 0; k <= n; k++)
      {
        for (int p = 0; p < 3; p++)
        {
          if (s[i] == '?')
          {
            if (p == 0 && j != 0)
              f[i][j][k][p] =
                  (f[i - 1][j - 1][k][1] + f[i - 1][j - 1][k][2]) % mod;
            else if (p == 1 && k != 0)
              f[i][j][k][p] =
                  (f[i - 1][j][k - 1][0] + f[i - 1][j][k - 1][2]) % mod;
            else if (p == 2)
              f[i][j][k][p] = (f[i - 1][j][k][0] + f[i - 1][j][k][1]) % mod;
          }
          else if (s[i] != ch[p])
            continue;
          else if (s[i] == 'a' && j != 0)
            f[i][j][k][p] =
                (f[i - 1][j - 1][k][1] + f[i - 1][j - 1][k][2]) % mod;
          else if (s[i] == 'b' && k != 0)
            f[i][j][k][p] =
                (f[i - 1][j][k - 1][0] + f[i - 1][j][k - 1][2]) % mod;
          else if (s[i] == 'c')
            f[i][j][k][p] = (f[i - 1][j][k][0] + f[i - 1][j][k][1]) % mod;
        }
      }
    }
  }
  for (int i = 0; i <= n; i++)
  {
    for (int j = 0; j <= n; j++)
    {
      pre[i][j][max(0, n - i - j)] =
          (f[n][i][j][0] + f[n][i][j][1] + f[n][i][j][2]) % mod;
    }
  }
  for (int i = 0; i <= n; i++)
  {
    for (int j = 0; j <= n; j++)
    {
      for (int k = 0; k <= n; k++)
      {
        if (i)
          pre[i][j][k] = (pre[i][j][k] + pre[i - 1][j][k]) % mod;
      }
    }
  }
  for (int i = 0; i <= n; i++)
  {
    for (int j = 0; j <= n; j++)
    {
      for (int k = 0; k <= n; k++)
      {
        if (j)
          pre[i][j][k] = (pre[i][j][k] + pre[i][j - 1][k]) % mod;
      }
    }
  }
  for (int i = 0; i <= n; i++)
  {
    for (int j = 0; j <= n; j++)
    {
      for (int k = 0; k <= n; k++)
      {
        if (k)
          pre[i][j][k] = (pre[i][j][k] + pre[i][j][k - 1]) % mod;
      }
    }
  }
  while (q--)
  {
    int x, y, z;
    cin >> x >> y >> z;
    cout << pre[min(n, A + x)][min(n, B + y)][min(n, C + z)] << endl;
  }
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t = 1;
  while (t--)
    solve();
}