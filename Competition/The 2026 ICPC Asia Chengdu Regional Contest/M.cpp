#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
const int inf = 1e18, N = 1e6 + 5;
int n, ma[N][30], lg2[N];

int max(int a, int b)
{
  return a > b ? a : b;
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

void solve()
{
  cin >> n;
  vector<pii> seg(n + 5);
  for (int i = 1; i <= n; i++)
    cin >> seg[i].fi >> seg[i].se;
  int idx = 0, mx = 0;
  vector<int> f(n + 5), pre(n + 5, -inf);
  f[1] = 1;
  for (int i = 1; i <= n; i++)
    ma[i][0] = seg[i].fi, pre[i] = max(pre[i - 1], seg[i].se);
  get_st();
  for (int i = 2; i <= n; i++)
  {
    int l = 1, r = i - 1;
    while (l < r)
    {
      int mid = (l + r) >> 1;
      if (pre[mid] >= getmax(mid + 1, i))
        r = mid;
      else
        l = mid + 1;
    }
    if (pre[l] < getmax(l + 1, i))
      f[i] = f[i - 1] + 1;
    else
      f[i] = f[l - 1] + 1;
  }
  cout << f[n] << endl;
}

signed main()
{
  lg2[0] = -1;
  for (int i = 1; i < N; i++)
    lg2[i] = lg2[i >> 1] + 1;
  int t;
  cin >> t;
  while (t--)
    solve();
}
