#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int mod = 998244353, N = 4e5 + 5;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
vector<int> h[N];
int f[N], finv[N], a[N], ma[N][30], dfn[N], tim = 0, lg2[N];
int n, k, sz[N], mx[N], up[N];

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

void get()
{
  f[0] = 1, finv[0] = 1;
  int n = N - 2;
  for (int i = 1; i <= n; i++)
  {
    f[i] = (f[i - 1] * (ll)i) % mod;
  }
  finv[n] = fast_pow(f[n], mod - 2);
  for (int i = n - 1; i; i--)
  {
    finv[i] = (finv[i + 1] * (ll)(i + 1)) % mod;
  }
}

ll C(ll n, ll m)
{
  if (n < m || m < 0)
    return 0;
  return ((f[n] * finv[m] % mod) * finv[n - m]) % mod;
}

void get_st()
{
  for (int i = 1; i <= lg2[n]; i++)
  {
    for (int j = 1; j + (1 << i) - 1 <= n; j++)
    {
      ma[j][i] = max(ma[j][i - 1], ma[j + (1 << (i - 1))][i - 1]);
    }
  }
}

int getmax(int l, int r)
{
  int d = lg2[r - l + 1];
  return max(ma[l][d], ma[r - (1 << d) + 1][d]);
}

void dfs(int u, int fa)
{
  ma[dfn[u] = ++tim][0] = a[u];
  sz[u] = 1, mx[u] = a[u];
  for (auto &v : h[u])
  {
    if (v == fa)
      continue;
    dfs(v, u);
    mx[u] = max(mx[u], mx[v]);
    sz[u] += sz[v];
  }
}

void init()
{
  tim = 0;
  for (int i = 1; i <= n; i++)
    h[i].clear(), up[i] = 0;
}

void solve()
{
  cin >> n >> k;
  init();
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i < n; i++)
  {
    int u, v;
    cin >> u >> v;
    h[u].push_back(v);
    h[v].push_back(u);
  }
  dfs(1, 0);
  get_st();
  for (int i = 1; i <= n; i++)
  {
    int L = dfn[i], R = dfn[i] + sz[i] - 1;
    if (L - 1 >= 1)
      up[i] = max(up[i], getmax(1, L - 1));
    if (R + 1 <= n)
      up[i] = max(up[i], getmax(R + 1, n));
  }
  int ans = 0;
  for (int i = 1; i <= n; i++)
  {
    mx[i] %= mod, up[i] %= mod;
    int up_sz = n - sz[i], p;
    if (up_sz)
      p = C(n - 1 - sz[i], k - sz[i] + 1) * fast_pow(C(n - 1, k), mod - 2) %
          mod;
    else
      p = C(n - sz[i], k - sz[i] + 1) * fast_pow(C(n - 1, k), mod - 2) % mod;
    ans = (ans + p * mx[i] % mod) % mod;
    p = C(n - 1 - up_sz, k - up_sz + 1) * fast_pow(C(n - 1, k), mod - 2) % mod;
    ans = (ans + p * up[i] % mod) % mod;
  }
  cout << ans << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  get();
  lg2[0] = -1;
  for (int i = 1; i < N; i++)
    lg2[i] = lg2[i >> 1] + 1;
  int t;
  cin >> t;
  while (t--)
    solve();
}