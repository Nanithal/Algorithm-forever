#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1e5 + 5;

int max(int a, int b)
{
  return a > b ? a : b;
}
int min(int a, int b)
{
  return a < b ? a : b;
}
int tr_cnt[N], tr_sum[N], n;

struct node
{
  int w, r;
  bool operator<(const node &other) const
  {
    return r > other.r;
  }
};

int lowbit(int x)
{
  return x & (-x);
}

void add(int x, int cnt, int val)
{
  for (int i = x; i <= n; i += lowbit(i))
  {
    tr_cnt[i] += cnt;
    tr_sum[i] += cnt * val;
  }
}

int get_kth_sum(int k, vector<int> &v)
{
  if (k <= 0)
    return 0;
  int pos = 0, mx = 1;
  int res = 0;
  while (mx <= n)
    mx <<= 1;
  mx >>= 1;
  for (int i = mx; i; i >>= 1)
  {
    int next = pos + i;
    if (next < n && tr_cnt[next] < k)
    {
      k -= tr_cnt[next];
      res += tr_sum[next];
      pos = next;
    }
  }
  res += k * v[pos + 1];
  return res;
}

bool check(int x, int limit, vector<int> &v)
{
  int sum = get_kth_sum(x, v);
  return (sum + x - 1) / x <= limit;
}

void solve()
{
  cin >> n;
  vector<node> a(n + 5);
  vector<int> v(1);
  for (int i = 1; i <= n; i++)
    cin >> a[i].w, tr_cnt[i] = tr_sum[i] = 0, v.push_back(a[i].w);
  for (int i = 1; i <= n; i++)
    cin >> a[i].r;
  sort(a.begin() + 1, a.begin() + n + 1);
  sort(v.begin() + 1, v.begin() + n + 1);
  int ans = 0;
  for (int i = 1; i <= n; i++)
  {
    int limit = a[i].r;
    int idx = lower_bound(v.begin() + 1, v.begin() + n + 1, a[i].w) - v.begin();
    add(idx, 1, a[i].w);
    int l = 0, r = i;
    while (l < r)
    {
      int mid = (l + r + 1) >> 1;
      if (check(mid, limit, v))
        l = mid;
      else
        r = mid - 1;
    }
    ans = max(ans, l);
  }
  cout << ans << endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}