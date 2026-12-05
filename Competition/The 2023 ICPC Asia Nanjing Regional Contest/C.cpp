#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second

int p, m;

bool check_odd(int x)
{
  __int128 xx = x * 2 - 1, pp = p;
  __int128 res;
  res = ((xx * pp + 1) ^ (pp - 1));
  return res <= m;
}

bool check_even(int x)
{
  __int128 xx = (x - 1) * 2, pp = p;
  __int128 res;
  res = ((xx * pp + 1) ^ (pp - 1));
  return res <= m;
}

void solve()
{
  cin >> p >> m;
  int ans = 0;
  int l = 1, r = 2 * m;
  while (l < r)
  {
    int mid = (l + r + 1) >> 1;
    if (check_odd(mid))
      l = mid;
    else
      r = mid - 1;
  }
  if (check_odd(l))
    ans += l;
  l = 1, r = 2 * m;
  while (l < r)
  {
    int mid = (l + r + 1) >> 1;
    if (check_even(mid))
      l = mid;
    else
      r = mid - 1;
  }
  if (check_even(l))
    ans += l;
  cout << ans << endl;
}

signed main()
{
  int t = 1;
  cin >> t;
  while (t--)
    solve();
}