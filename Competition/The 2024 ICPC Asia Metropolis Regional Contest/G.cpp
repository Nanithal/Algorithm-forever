#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
const int N = 1e5 + 5;
int a[N], b[N], c[N], n;

int floor(int b, int a)
{ // 下
  if (b == 0)
    return 0;
  __int128 k = (__int128)a * b;
  a = llabs(a), b = llabs(b);
  if (k > 0)
    return b / a;
  return (b + a - 1) / a * (-1);
}

int ceil(int b, int a)
{ // 上
  if (b == 0)
    return 0;
  __int128 k = (__int128)a * b;
  a = llabs(a), b = llabs(b);
  if (k > 0)
    return (b + a - 1) / a;
  return b / a * (-1);
}

bool check(int x)
{
  int res = 0;
  vector<pii> seg;
  for (int i = 1; i <= n; i++)
  {
    int l, r;
    if (a[i] == 0)
    {
      if (b[i] < x)
        continue;
      l = 1, r = n;
      seg.push_back({l, r});
    }
    else if (a[i] < 0)
    {
      r = floor(x - b[i], a[i]);
      if (r < c[1])
        continue;
      int ridx = upper_bound(c + 1, c + n + 1, r) - c - 1;
      seg.push_back({1, ridx});
    }
    else
    {
      l = ceil(x - b[i], a[i]);
      if (l > c[n])
        continue;
      int lidx = lower_bound(c + 1, c + n + 1, l) - c;
      seg.push_back({lidx, n});
    }
  }
  int m = seg.size();
  sort(seg.begin(), seg.end());
  priority_queue<int, vector<int>, greater<int>> heap;
  int j = 0;
  for (int i = 1; i <= n; i++)
  {
    while (j < m && i >= seg[j].fi)
    {
      heap.push(seg[j].se);
      j++;
    }
    while (heap.size() && heap.top() < i)
      heap.pop();
    if (heap.size())
      heap.pop(), res++;
  }
  return res >= n - res;
}

void solve()
{
  cin >> n;
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= n; i++)
    cin >> b[i];
  for (int i = 1; i <= n; i++)
    cin >> c[i];
  sort(c + 1, c + n + 1);
  int l = -2e18, r = 2e18;
  while (l < r)
  {
    int mid = (l + r + 1) >> 1;
    if (check(mid))
      l = mid;
    else
      r = mid - 1;
  }
  cout << l << endl;
  // cout<<101*651+48763<<endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}