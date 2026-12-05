#include <bits/stdc++.h>
using namespace std;
#define int long long
const int inf = 1e18, N = 2e5 + 5;
int a[N], n, q, sz;
int tr_cnt[2 * N], tr_sum[2 * N];

struct act
{
  int idx, val;
};

int lowbit(int x)
{
  return x & (-x);
}

void add(int x, int cnt, int val)
{
  for (int i = x; i <= sz; i += lowbit(i))
  {
    tr_cnt[i] += cnt;
    tr_sum[i] += 1LL * val * cnt;
  }
}

int get_kth_sum(int k, vector<int> &v)
{
  if (k <= 0)
    return 0;
  int pos = 0, mx = 1;
  int res = 0;
  while (mx <= sz)
    mx <<= 1;
  mx >>= 1;
  for (int i = mx; i; i >>= 1)
  {
    int next = pos + i;
    if (next < sz && tr_cnt[next] < k)
    {
      k -= tr_cnt[next];
      res += tr_sum[next];
      pos = next;
    }
  }
  res += k * v[pos + 1];
  return res;
}

bool check(int x, vector<int> &v)
{
  return get_kth_sum(x, v) <= 0;
}

void solve()
{
  cin >> n >> q;
  vector<int> v(1);
  int count = 0;
  for (int i = 1; i <= n; i++)
    cin >> a[i], v.push_back(a[i]), count += (a[i] <= 0);
  vector<act> ACT(q + 5);
  for (int i = 1; i <= q; i++)
  {
    int idx, val;
    cin >> idx >> val;
    v.push_back(val);
    ACT[i] = {idx, val};
  }
  sort(v.begin() + 1, v.end());
  v.erase(unique(v.begin() + 1, v.end()), v.end());
  sz = v.size() - 1;
  for (int i = 1; i <= n; i++)
  {
    int idx = lower_bound(v.begin() + 1, v.begin() + sz + 1, a[i]) - v.begin();
    add(idx, 1, a[i]);
  }
  for (int i = 1; i <= q; i++)
  {
    int idx = ACT[i].idx, val = ACT[i].val;
    int id = lower_bound(v.begin() + 1, v.begin() + sz + 1, a[idx]) - v.begin();
    count -= (a[idx] <= 0);
    add(id, -1, a[idx]);
    a[idx] = val;
    count += (a[idx] <= 0);
    id = lower_bound(v.begin() + 1, v.begin() + sz + 1, a[idx]) - v.begin();
    add(id, 1, a[idx]);
    if (count == 0 || count == n)
    {
      cout << 1 << endl;
      continue;
    }
    int l = 1, r = n;
    while (l < r)
    {
      int mid = (l + r + 1) >> 1;
      if (check(mid, v))
        l = mid;
      else
        r = mid - 1;
    }
    int res = l - count + 1;
    cout << res << endl;
  }
}

signed main()
{
  int t = 1;
  while (t--)
    solve();
}
