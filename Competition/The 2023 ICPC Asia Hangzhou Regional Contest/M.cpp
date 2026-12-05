#include <bits/stdc++.h>
using namespace std;
#define int long long
const int inf = 1e17;
int n;

void solve()
{
  cin >> n;
  vector<int> a(n + 5), pre(n + 5);
  int mn = inf, mn_id;
  for (int i = 1; i <= n; i++)
  {
    cin >> a[i];
    pre[i] = pre[i - 1] + a[i];
    if (a[i] < mn)
      mn = a[i], mn_id = i;
  }
  double ans = 0;
  for (int i = mn_id + 1; i <= n; i++)
  {
    int r = i, l = mn_id - 1;
    double res = (pre[r] - pre[l - 1]) * 1.0 / (r - l + 1);
    ans = max(ans, res);
    l = 1;
    res = (pre[r] - pre[l - 1]) * 1.0 / (r - l + 1);
    ans = max(ans, res);
  }
  printf("%.14f\n", ans);
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
};
