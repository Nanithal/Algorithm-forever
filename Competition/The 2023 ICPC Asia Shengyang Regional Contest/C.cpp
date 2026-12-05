#include <bits/stdc++.h>
using namespace std;
#define int long long

int x, y;

void solve()
{
  cin >> x >> y;
  int ans = 0;
  if (y == 2)
  {
    ans = (3 - x) * 2;
    cout << ans << endl;
    return;
  }
  ans = 4 - x;
  cout << ans << endl;
}

signed main()
{
  int t = 1;
  while (t--)
    solve();
}
