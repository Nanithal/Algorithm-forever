#include <bits/stdc++.h>
using namespace std;
#define endl '\n' // 交互题删掉这个
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int mod = 1e9 + 7;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, k, f[105], cnt[105], t[1005];
vector<vector<int>> g(105, vector<int>(105)), mat(2, vector<int>(105));

void work1()
{
  for (int i = 1; i < k; i++)
  {
    if (!t[i])
      f[1]++;
  }
  f[1]++;
  for (int i = 2; i <= n; i++)
  {
    f[i] = (f[i - 1] + 1) % mod;
    for (int j = 1; j < k; j++)
    {
      if (i - 1 - t[j] >= 0)
      {
        f[i] = (f[i] + (f[i - 1] - f[i - 1 - t[j]] + mod) % mod) % mod;
        f[i] = (f[i] + 1) % mod;
      }
    }
  }
  cout << f[n] << endl;
}

void mul(vector<vector<int>> &c, vector<vector<int>> &a, vector<vector<int>> &b,
         int n, int p, int m)
{
  vector<vector<int>> t(n + 5, vector<int>(m + 5));
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
    {
      for (int k = 1; k <= p; k++)
      {
        t[i][j] = (t[i][j] + (a[i][k] * b[k][j]) % mod) % mod;
      }
    }
  }
  for (int i = 1; i <= n; i++)
    for (int j = 1; j <= m; j++)
      c[i][j] = t[i][j];
}

void fast_pow(ll k)
{
  while (k)
  {
    if (k & 1)
      mul(mat, mat, g, 1, 102, 102);
    mul(g, g, g, 102, 102, 102);
    k >>= 1;
  }
}

void work2()
{
  for (int i = 1; i < k; i++)
  {
    if (!t[i])
      f[1]++;
  }
  f[1]++;
  for (int i = 2; i <= 100; i++)
  {
    f[i] = (f[i - 1] + 1) % mod;
    for (int j = 1; j < k; j++)
    {
      if (i - 1 - t[j] >= 0)
      {
        f[i] = (f[i] + (f[i - 1] - f[i - 1 - t[j]] + mod) % mod) % mod;
        f[i] = (f[i] + 1) % mod;
      }
    }
  }
  mat[1][1] = k;
  for (int i = 1; i <= 101; i++)
    mat[1][i + 1] = f[101 - i];
  g[1][1] = g[1][2] = 1;
  g[2][2] = (k - cnt[0] + mod) % mod;
  for (int i = 3; i <= 102; i++)
    g[i][2] = (-cnt[i - 2] + mod) % mod;
  for (int i = 3; i <= 102; i++)
    g[i - 1][i] = 1;
  fast_pow(n - 100);
  cout << mat[1][2] << endl;
}

void solve()
{
  cin >> n >> k;
  for (int i = 1; i < k; i++)
  {
    cin >> t[i];
    cnt[t[i]]++;
  }
  if (n <= 100)
    work1();
  else
    work2();
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr); // 交互题注释掉这个和上面的#define endl '\n'
  int t = 1;
  while (t--)
    solve();
}