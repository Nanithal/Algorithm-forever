#include <bits/stdc++.h>
using namespace std;
#define int long long
const int inf = 1e18;
int x, y, z, a, b, c;

int max(int a, int b)
{
  return a > b ? a : b;
}
int min(int a, int b)
{
  return a < b ? a : b;
}

int get(int cnt, int x, int y, int z)
{
  int m = max(0, cnt - min(x, y));
  int res = cnt * b, xx = max(0, x - cnt), yy = max(0, y - cnt);
  res += (xx + 1) / 2 * a + (yy + 1) / 2 * c;
  m += (xx & 1) + (yy & 1);
  z = max(0, z - m);
  res += (z + 1) / 2 * min({a, b, c});
  return res;
}

void solve()
{
  cin >> x >> y >> z >> a >> b >> c;
  int ans = inf;
  for (int i = 0; i <= max(x, y); i++)
  {
    ans = min(ans, get(i, x, y, z));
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