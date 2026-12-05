#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 1e5 + 5, inf = 1e18;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, F, tr[4 * N], nxt[N], ans;
vector<int> step;

struct seg
{
  int l, r, id;
  bool operator<(const seg &other) const
  {
    if (l != other.l)
      return l < other.l;
    return r < other.r;
  }
};
seg s[N];

void up(int i)
{
  tr[i] = min(tr[i << 1], tr[i << 1 | 1]);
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
    tr[i] += jobv;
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
  int mid = (l + r) >> 1, res = inf;
  if (jobl <= mid)
    res = min(res, query(jobl, jobr, l, mid, i << 1));
  if (jobr > mid)
    res = min(res, query(jobl, jobr, mid + 1, r, i << 1 | 1));
  return res;
}

void dfs(int x)
{
  if (x == n)
    return;
  step.push_back(s[nxt[x]].id);
  dfs(nxt[x]);
  for (int i = nxt[x] - 1; i > x; i--)
    step.push_back(s[i].id);
}

void solve()
{
  step.clear(), ans = inf;
  cin >> n >> F;
  for (int i = 1; i <= n; i++)
  {
    cin >> s[i].l >> s[i].r;
    s[i].id = i;
  }
  sort(s + 1, s + n + 1);
  build(1, n, 1);
  vector<int> f(n + 5), mn(n + 5, inf), mn_id(n + 5), pre(n + 5);
  for (int i = 1; i <= n; i++)
    pre[i] = pre[i - 1] + s[i].r - s[i].l;
  f[n] = s[n].r - s[n].l;
  mn[n] = f[n] + pre[n - 1] + s[n].l;
  mn_id[n] = n;
  modify(n, n, f[n] + pre[n - 1], 1, n, 1);
  map<int, int> mp;
  mp[f[n] + pre[n - 1]] = n;
  for (int i = n - 1; i; i--)
  {
    seg tmp = {s[i].r, inf, 0};
    int idx = upper_bound(s + i + 1, s + n + 1, tmp) - s - 1;
    if (idx == i)
    {
      f[i] = mn[idx + 1] - s[i].r - pre[i - 1];
      nxt[i] = mn_id[idx + 1];
      modify(i, i, f[i] + pre[i - 1], 1, n, 1);
      mp[f[i] + pre[i - 1]] = i;
      mn_id[i] = mn_id[i + 1], mn[i] = mn[i + 1];
      if (f[i] + pre[i - 1] + s[i].l <= mn[i + 1])
      {
        mn_id[i] = i, mn[i] = f[i] + pre[i - 1] + s[i].l;
      }
      continue;
    }
    int mn_val = query(i + 1, idx, 1, n, 1);
    int id = mp[mn_val];
    if (mn_val <= mn[idx + 1] - s[i].r)
    {
      nxt[i] = id, f[i] = mn_val - pre[i - 1];
    }
    else
    {
      nxt[i] = mn_id[idx + 1], f[i] = mn[idx + 1] - s[i].r - pre[i - 1];
    }
    modify(i, i, f[i] + pre[i - 1], 1, n, 1);
    mp[f[i] + pre[i - 1]] = i;
    mn_id[i] = mn_id[i + 1], mn[i] = mn[i + 1];
    if (f[i] + pre[i - 1] + s[i].l <= mn[i + 1])
    {
      mn_id[i] = i, mn[i] = f[i] + pre[i - 1] + s[i].l;
    }
  }
  for (int i = 1; i <= n; i++)
  {
    ans = min(ans, f[i] + pre[i - 1] + max(s[i].l - F, 0));
  }
  for (int i = 1; i <= n; i++)
  {
    int val = f[i] + pre[i - 1] + max(s[i].l - F, 0);
    if (val == ans)
    {
      step.push_back(s[i].id);
      dfs(i);
      for (int j = i - 1; j; j--)
        step.push_back(s[j].id);
      break;
    }
  }
  cout << ans << endl;
  for (auto &p : step)
    cout << p << ' ';
  cout << endl;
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