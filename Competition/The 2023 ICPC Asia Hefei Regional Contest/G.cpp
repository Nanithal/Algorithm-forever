#include <bits/stdc++.h>
using namespace std;
#define endl '\n' // 交互题删掉这个
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 2e5 + 5, inf = 1e15;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, m, k, f[N][6][2], pre[N];
string s;

bool check(int x)
{
  for (int i = 1; i <= n; i++)
  {
    for (int j = 0; j <= k; j++)
    {
      f[i][j][0] = f[i][j][1] = inf;
      if (s[i] == '0')
        f[i][j][0] = f[i - 1][j][1];
      f[i][j][0] = min(f[i][j][0], f[i - 1][j][0]);
      if (i >= x && j >= 1)
        f[i][j][1] = f[i - x][j - 1][0] + x - (pre[i] - pre[i - x]);
    }
  }
  return min(f[n][k][0], f[n][k][1]) <= m;
}

void solve()
{
  cin >> n >> m >> k >> s;
  s = ' ' + s;
  for (int i = 1; i <= n; i++)
    pre[i] = pre[i - 1] + (s[i] == '1');
  f[0][0][1] = inf;
  for (int i = 1; i <= k; i++)
    f[0][i][0] = f[0][i][1] = inf;
  int l = 1, r = n;
  while (l < r)
  {
    int mid = (l + r + 1) >> 1;
    if (check(mid))
      l = mid;
    else
      r = mid - 1;
  }
  if (check(l))
    cout << l << endl;
  else
    cout << -1 << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr); // 交互题注释掉这个和上面的#define endl '\n'
  int t = 1;
  while (t--)
    solve();
}