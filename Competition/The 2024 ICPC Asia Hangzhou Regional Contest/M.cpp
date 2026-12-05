#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 5e4 + 5, inf = 1e18;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, k, m;

struct tree
{
  int sum, gc;
} tr[4 * N];

int a[N], d[N], mi[N][30], lg2[N];

int gcd(int a, int b)
{
  a = llabs(a), b = llabs(b);
  return b ? gcd(b, a % b) : a;
}

void up(int i)
{
  tr[i].sum = tr[i << 1].sum + tr[i << 1 | 1].sum;
  tr[i].gc = gcd(tr[i << 1].gc, tr[i << 1 | 1].gc);
}

void build(int l, int r, int i)
{
  if (l == r)
  {
    tr[i].sum = tr[i].gc = d[l];
  }
  else
  {
    int mid = (l + r) >> 1;
    build(l, mid, i << 1);
    build(mid + 1, r, i << 1 | 1);
    up(i);
  }
}

void modify(int jobl, int jobr, int jobv, int l, int r, int i)
{
  if (l >= jobl && r <= jobr)
  {
    tr[i].sum += jobv, tr[i].gc += jobv;
  }
  else
  {
    int mid = (l + r) >> 1;
    if (jobl <= mid)
      modify(jobl, jobr, jobv, l, mid, i << 1);
    if (jobr > mid)
      modify(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
    up(i);
  }
}

tree query(int jobl, int jobr, int l, int r, int i)
{
  if (jobl > jobr)
    return {0, 0};
  if (l >= jobl && r <= jobr)
    return tr[i];
  int mid = (l + r) >> 1, sum = 0, gc = 0;
  if (jobl <= mid)
  {
    tree tep = query(jobl, jobr, l, mid, i << 1);
    sum += tep.sum;
    gc = gcd(gc, tep.gc);
  }
  if (jobr > mid)
  {
    tree tep = query(jobl, jobr, mid + 1, r, i << 1 | 1);
    sum += tep.sum;
    gc = gcd(gc, tep.gc);
  }
  return {sum, gc};
}

int get_gcd(int l, int r)
{
  int res = gcd(query(1, l, 1, m, 1).sum, query(l + 1, r, 1, m, 1).gc);
  return res;
}

void get_st(int n)
{
  for (int i = 1; i <= lg2[n]; i++)
  {
    for (int j = 1; j + (1 << i) - 1 <= n; j++)
    {
      mi[j][i] = min(mi[j][i - 1], mi[j + (1 << (i - 1))][i - 1]);
    }
  }
}

int getmin(int l, int r)
{
  int d = lg2[r - l + 1];
  return min(mi[l][d], mi[r - (1 << d) + 1][d]);
}

void solve()
{
  m = 0;
  cin >> n >> k;
  vector<int> v(n + 5);
  int mn = inf;
  for (int i = 1; i <= n; i++)
    cin >> v[i], mn = min(mn, v[i]);
  for (int i = 1; i <= n; i++)
  {
    a[++m] = v[i];
    int j = i;
    while (j <= n && v[j] == v[i])
      j++;
    i = j - 1;
  }
  for (int i = 1; i <= m; i++)
    d[i] = a[i] - a[i - 1], mi[i][0] = a[i];
  if (m == 1)
  {
    cout << k << ' ' << (1 + k) * k / 2 << endl;
    return;
  }
  get_st(m);
  build(1, m, 1);
  vector<pii> seg(m + 5);
  for (int i = 1; i <= m; i++)
  {
    int L, R, l, r;
    l = 1, r = i;
    while (l < r)
    {
      int mid = (l + r) >> 1;
      if (getmin(mid, i) == a[i])
        r = mid;
      else
        l = mid + 1;
    }
    L = l;
    l = i, r = m;
    while (l < r)
    {
      int mid = (l + r + 1) >> 1;
      if (getmin(i, mid) == a[i])
        l = mid;
      else
        r = mid - 1;
    }
    R = l;
    seg[i] = {L, R};
  }
  int GCD = 0;
  for (int i = 1; i <= m; i++)
    GCD = gcd(GCD, a[i] - mn);
  vector<int> g(m + 5);
  for (int i = 1; i <= m; i++)
  {
    int l = seg[i].fi, r = seg[i].se;
    if (l == r)
      continue;
    modify(l, l, -a[i], 1, m, 1);
    if (r + 1 <= m)
      modify(r + 1, r + 1, a[i], 1, m, 1);
    int gc = get_gcd(l, r);
    if (gc <= a[i])
    {
      cout << 0 << ' ' << 0 << endl;
      return;
    }
    g[i] = gc;
    modify(l, l, a[i], 1, m, 1);
    if (r + 1 <= m)
      modify(r + 1, r + 1, -a[i], 1, m, 1);
  }
  int sum = 0, cnt = 0;
  vector<int> fac;
  for (int i = 1; i * i <= GCD; i++)
  {
    if (GCD % i == 0)
    {
      if (i > mn && i <= mn + k)
        fac.push_back(i);
      if (GCD / i > mn && i * i != GCD && GCD / i <= mn + k)
        fac.push_back(GCD / i);
    }
  }
  for (auto &p : fac)
  {
    bool ok = true;
    int d = p - mn;
    for (int i = 1; i <= m; i++)
    {
      if (g[i] % (a[i] + d))
      {
        ok = false;
        break;
      }
    }
    if (ok)
      cnt++, sum += d;
  }
  cout << cnt << ' ' << sum << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  lg2[0] = -1;
  for (int i = 1; i < N; i++)
    lg2[i] = lg2[i >> 1] + 1;
  int t;
  cin >> t;
  while (t--)
    solve();
}