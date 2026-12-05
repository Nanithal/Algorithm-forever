#include <bits/stdc++.h>
using namespace std;
#define int long long
const int inf = 5e18;
int min(int a, int b)
{
  return a < b ? a : b;
}
int max(int a, int b)
{
  return a > b ? a : b;
}

int n, m, x, y, z;

void solve()
{
  cin >> n >> m >> x >> y >> z;
  vector<vector<int>> f(m + 5, vector<int>(n + 5));
  vector<int> pre(n + 5), suf(n + 5);
  pre[0] = suf[n + 1] = inf;
  vector<int> a(n + 5), b(m + 5);
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= m; i++)
    cin >> b[i];
  for (int i = 1; i <= n; i++)
  {
    f[1][i] = x + (i - 1) * z + llabs(b[1] - a[i]) * y;
  }
  for (int j = 1; j <= n; j++)
    pre[j] = min(pre[j - 1], f[1][j] - j * z);
  for (int j = n; j; j--)
    suf[j] = min(suf[j + 1], f[1][j] - j * z);
  for (int i = 2; i <= m; i++)
  {
    for (int j = 1; j <= n; j++)
    {
      f[i][j] = pre[j - 1] + (j - 1) * z;
      f[i][j] = min(f[i][j], suf[j] + (n + j - 1) * z + x);
      f[i][j] += llabs(a[j] - b[i]) * y;
    }
    for (int j = 1; j <= n; j++)
      pre[j] = min(pre[j - 1], f[i][j] - j * z);
    for (int j = n; j; j--)
      suf[j] = min(suf[j + 1], f[i][j] - j * z);
  }
  int ans = inf;
  for (int i = 1; i <= n; i++)
    ans = min(ans, f[m][i] + (n - i) * z);
  cout << ans << endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}
