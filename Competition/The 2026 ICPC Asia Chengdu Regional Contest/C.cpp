#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int mod = 998244353, N = 105, M = 1e4 + 5;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, m, f[N][N][M];

void get()
{
  f[0][0][0] = 1;
  for (int i = 1; i < N; i++)
  {
    for (int j = 0; j < N; j++)
    {
      for (int k = 0; k < M; k++)
      {
        f[i][j][k] = f[i - 1][j][k];
        if (k >= i && j)
          f[i][j][k] = (f[i][j][k] + f[i - 1][j - 1][k - i]) % mod;
      }
    }
  }
}

ll fast_pow(ll a, ll b)
{
  ll res = 1;
  a %= mod;
  while (b)
  {
    if (b & 1)
      res = (res * a) % mod;
    a = (a * a) % mod;
    b >>= 1;
  }
  return res;
}

void solve()
{
  cin >> n >> m;
  vector<int> idx(m + 5), val(m + 5);
  for (int i = 1; i <= m; i++)
    cin >> idx[i] >> val[i];
  if (!m)
  {
    cout << fast_pow(2, n - 1) << endl;
    return;
  }
  vector<vector<int>> g(n + 5, vector<int>(n + 5));
  for (int i = 0; i <= idx[1]; i++)
    g[1][i] = f[idx[1] - 1][i][val[1]];
  for (int i = 2; i <= m; i++)
  {
    int len = idx[i] - idx[i - 1];
    for (int j = 0; j < idx[i]; j++)
    {
      for (int k = j; k >= max(0, j - len); k--)
      {
        if (val[i] - val[i - 1] - k * len < 0)
          continue;
        if (val[i] - val[i - 1] - k * len > 1e4)
        {
          cout << 0 << endl;
          return;
        }
        g[i][j] = (g[i][j] + (g[i - 1][k] *
                              f[len][j - k][val[i] - val[i - 1] - k * len]) %
                                 mod) %
                  mod;
      }
    }
  }
  int ans = 0;
  for (int i = 0; i < idx[m]; i++)
  {
    ans = (ans + g[m][i]) % mod;
  }
  ans = (ans * fast_pow(2, n - idx[m])) % mod;
  cout << ans << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  get();
  int t;
  cin >> t;
  while (t--)
    solve();
}