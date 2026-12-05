#include <bits/stdc++.h>
using namespace std;
#define int long long
const int N = 1005, MAXN = 1e6 + 5;
int n, m, g[N][N];
vector<int> xx[MAXN], yy[MAXN];

void solve()
{
  cin >> n >> m;
  vector<int> v(1);
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
      cin >> g[i][j], v.push_back(g[i][j]);
  }
  sort(v.begin() + 1, v.end());
  v.erase(unique(v.begin() + 1, v.end()), v.end());
  int kind = v.size() - 1;
  for (int i = 1; i <= n; i++)
  {
    for (int j = 1; j <= m; j++)
    {
      g[i][j] = lower_bound(v.begin() + 1, v.end(), g[i][j]) - v.begin();
      xx[g[i][j]].push_back(i);
      yy[g[i][j]].push_back(j);
    }
  }
  for (int i = 1; i <= kind; i++)
  {
    sort(xx[i].begin(), xx[i].end());
    sort(yy[i].begin(), yy[i].end());
  }
  int ans = 0;
  for (int i = 1; i <= kind; i++)
  {
    int pre = 0, sz = xx[i].size();
    for (int j = 0; j < sz; j++)
      ans += j * xx[i][j] - pre, pre += xx[i][j];
    pre = 0;
    for (int j = 0; j < sz; j++)
      ans += j * yy[i][j] - pre, pre += yy[i][j];
  }
  ans *= 2;
  cout << ans << endl;
}

signed main()
{
  int t = 1;
  // cin>>t;
  while (t--)
    solve();
}