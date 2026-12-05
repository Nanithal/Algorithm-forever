#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
typedef long long ll;
const int N = 4e5 + 5, mod = 998244353;
int n, fa[N], sz[N], a[N], b[N];
vector<int> h[N], g[N];
int f[N], finv[N], inv[N], p[N];
int ans = 0;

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

int find(int x)
{
  if (p[x] != x)
    p[x] = find(p[x]);
  return p[x];
}

void get()
{
  f[0] = 1, finv[0] = 1;
  n = N - 2;
  for (int i = 1; i <= n; i++)
  {
    f[i] = (f[i - 1] * (ll)i) % mod;
  }
  finv[n] = fast_pow(f[n], mod - 2);
  for (int i = n - 1; i; i--)
  {
    finv[i] = (finv[i + 1] * (ll)(i + 1)) % mod;
  }
  inv[1] = 1;
  for (int i = 2; i <= n; i++)
  {
    inv[i] = ((-mod / i * inv[mod % i]) % mod + mod) % mod;
  }
}

ll C(ll n, ll m)
{
  if (n < m)
    return 0;
  return ((f[n] * finv[m] % mod) * finv[n - m]) % mod;
}

void dfs(int u)
{
  sz[u] = 1;
  for (auto &v : h[u])
  {
    if (v == fa[u])
      continue;
    dfs(v);
    sz[u] += sz[v];
  }
}

int get_cnt(int x)
{
  int root = n;
  for (auto &v : g[x])
    root = min(root, v);
  dfs(root);
  int L = 0, R = 0;
  for (auto &u : h[root])
  {
    if (a[u] > b[root])
      L += sz[u];
    else
      R += sz[u];
  }
  int res = f[L] * f[R] % mod;
  for (auto &v : g[x])
  {
    if (v != root)
      res = (res * inv[sz[v]]) % mod;
  }
  return res;
}

void solve()
{
  cin >> n;
  for (int i = 1; i <= n; i++)
    h[i].clear(), p[i] = i, g[i].clear();
  for (int i = 2; i <= n; i++)
    cin >> fa[i];
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= n; i++)
    cin >> b[i];
  for (int i = 2; i <= n; i++)
  {
    if (max(a[i], b[i]) > min(a[fa[i]], b[fa[i]]))
    {
      h[i].push_back(fa[i]);
      h[fa[i]].push_back(i);
      int pu = find(i), pv = find(fa[i]);
      if (pu != pv)
        p[pu] = pv;
    }
  }
  for (int i = 1; i <= n; i++)
  {
    g[find(i)].push_back(i);
  }
  int ans = 1;
  for (int i = 1; i <= n; i++)
  {
    if (p[i] == i)
      ans = ans * get_cnt(i) % mod;
  }
  for (int i = 1; i <= n; i++)
  {
    if (p[i] == i)
      ans = ans * finv[g[i].size()] % mod;
  }
  ans = ans * f[n] % mod;
  cout << ans << endl;
}

signed main()
{
  int t = 1;
  get();
  cin >> t;
  while (t--)
    solve();
}