#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 2e5 + 5, maxn = 2e5 + 5;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, q, tr[4 * N];

int primes[maxn], pp = 0, minp[maxn], cnt[N];
void get_pri()
{
  for (int i = 2; i < maxn; i++)
  {
    if (!minp[i])
      primes[++pp] = i, minp[i] = i;
    for (int j = 1; i * primes[j] < maxn; j++)
    {
      minp[primes[j] * i] = primes[j];
      if (i % primes[j] == 0)
        break;
    }
  }
  cnt[1] = 1;
  for (int i = 2; i < N; i++)
  {
    int x = i;
    cnt[i] = 1;
    while (x > 1)
    {
      int p = minp[x], c = 1;
      while (x % p == 0)
        c++, x /= p;
      cnt[i] *= c;
    }
  }
}

int gcd(int a, int b)
{
  return b ? gcd(b, a % b) : a;
}

void up(int i)
{
  tr[i] = gcd(tr[i << 1], tr[i << 1 | 1]);
}

void build(int l, int r, int i)
{
  if (l == r)
    tr[i] = 0;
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
    tr[i] = jobv;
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

int query(int jobl, int jobr, int l, int r, int i)
{
  if (jobl > jobr)
    return 0;
  if (l >= jobl && r <= jobr)
    return tr[i];
  int mid = (l + r) >> 1, res = 0;
  if (jobl <= mid)
    res = gcd(res, query(jobl, jobr, l, mid, i << 1));
  if (jobr > mid)
    res = gcd(res, query(jobl, jobr, mid + 1, r, i << 1 | 1));
  return res;
}

void solve()
{
  cin >> n >> q;
  vector<int> v(n + 5);
  for (int i = 1; i <= n; i++)
    cin >> v[i];
  build(1, n, 1);
  for (int i = 1; i < n; i++)
  {
    if (v[i] > v[i + 1])
    {
      modify(i, i, i, 1, n, 1);
    }
  }
  int gc = query(1, n, 1, n, 1);
  if (gc == 0)
    cout << n << endl;
  else
    cout << cnt[gc] << endl;
  while (q--)
  {
    int p, x;
    cin >> p >> x;
    v[p] = x;
    if (p - 1 >= 1 && v[p - 1] > v[p])
      modify(p - 1, p - 1, p - 1, 1, n, 1);
    else if (p - 1 >= 1 && v[p - 1] <= v[p])
      modify(p - 1, p - 1, 0, 1, n, 1);
    if (p + 1 <= n && v[p] > v[p + 1])
      modify(p, p, p, 1, n, 1);
    else if (p + 1 <= n && v[p] <= v[p + 1])
      modify(p, p, 0, 1, n, 1);
    gc = query(1, n, 1, n, 1);
    if (gc == 0)
      cout << n << endl;
    else
      cout << cnt[gc] << endl;
  }
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  get_pri();
  int t;
  cin >> t;
  while (t--)
    solve();
}