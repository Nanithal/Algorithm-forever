#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 1e5 + 5;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, k;
vector<int> h[N];
int p[N];
int tr[4 * N], add[4 * N], sz[N];

void lazy(int i, int v, int n)
{
  add[i] += v;
  tr[i] += v * n;
}

void up(int i)
{
  tr[i] = tr[i << 1] + tr[i << 1 | 1];
}

void down(int i, int lcnt, int rcnt)
{
  if (add[i] != 0)
  {
    lazy(i << 1, add[i], lcnt);
    lazy(i << 1 | 1, add[i], rcnt);
    add[i] = 0;
  }
}

void build(int l, int r, int i)
{
  if (l == r)
    tr[i] = sz[l];
  else
  {
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
  }
  add[i] = 0;
}

void modify(int jobl, int jobr, int jobv, int l, int r, int i)
{
  if (l >= jobl && r <= jobr)
  {
    lazy(i, jobv, r - l + 1);
  }
  else
  {
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    if (jobl <= mid)
      modify(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid)
      modify(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
  }
}

int query(int jobl, int jobr, int l, int r, int i)
{
  if (l >= jobl && r <= jobr)
    return tr[i];
  int mid = (l + r) >> 1, res = 0;
  down(i, mid - l + 1, r - mid);
  if (jobl <= mid)
    res += query(jobl, jobr, l, mid, i << 1);
  if (jobr > mid)
    res += query(jobl, jobr, mid + 1, r, i << 1 | 1);
  return res;
}

bool cmp(pii &a, pii &b)
{
  return a.se - a.fi < b.se - b.fi;
}

bool check(vector<pii> &a)
{
  sort(a.begin() + 1, a.begin() + k + 1);
  if (a[1].fi != 1 || a[k].se != n)
    return false;
  for (int i = 2; i <= k; i++)
  {
    if (a[i].fi != a[i - 1].se + 1)
      return false;
  }
  return true;
}

void sol_1(vector<pii> &a)
{
  int root = a[k].fi;
  for (int i = 1; i <= k; i++)
  {
    if (a[i].fi != root)
      p[a[i].fi] = root;
    for (int j = a[i].fi + 1; j <= a[i].se; j++)
      p[j] = j - 1;
  }
  for (int i = 1; i <= n; i++)
    cout << p[i] << ' ';
  cout << endl;
}

void sol_2(vector<pii> &a)
{
  int root = a[k].fi;
  int m = a[k].se - a[k].fi;
  for (int i = 1; i <= m; i++)
    sz[i] = i;
  for (int i = 1; i <= k; i++)
  {
    for (int j = a[i].fi + 1; j <= a[i].se; j++)
      p[j] = j - 1;
  }
  build(1, m, 1);
  for (int i = 1; i < k; i++)
  {
    int len = a[i].se - a[i].fi + 1;
    int l = 1, r = m;
    while (l < r)
    {
      int mid = (l + r) >> 1;
      if (query(mid, mid, 1, m, 1) >= len)
        r = mid;
      else
        l = mid + 1;
    }
    int val = query(l, l, 1, m, 1);
    if (val < len)
    {
      cout << "IMPOSSIBLE" << endl;
      return;
    }
    p[a[i].fi] = a[k].se - l;
    if (l + 1 <= m)
      modify(l + 1, m, len, 1, m, 1);
  }
  for (int i = 1; i <= n; i++)
    cout << p[i] << ' ';
  cout << endl;
}

void solve()
{
  cin >> n >> k;
  for (int i = 1; i <= n; i++)
    p[i] = 0;
  int root = 0, mx1 = 0, mx2 = 0;
  vector<pii> a(k + 5);
  for (int i = 1; i <= k; i++)
    cin >> a[i].fi >> a[i].se;
  if (!check(a))
  {
    cout << "IMPOSSIBLE" << endl;
    return;
  }
  sort(a.begin() + 1, a.begin() + k + 1, cmp);
  if (a[k].se - a[k].fi == 0 && n != 1)
  {
    cout << "IMPOSSIBLE" << endl;
    return;
  }
  if (k == 1 || a[k - 1].se - a[k - 1].fi < a[k].se - a[k].fi)
    sol_1(a);
  else
    sol_2(a);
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