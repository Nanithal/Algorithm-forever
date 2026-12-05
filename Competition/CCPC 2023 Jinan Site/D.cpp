#include <bits/stdc++.h>
using namespace std;
#define int long long
int la, lb, ra, rb, lena, lenb;
int max(int a, int b)
{
  return a > b ? a : b;
}

int get(int x)
{
  int mx = 0;
  while (x)
  {
    mx = max(mx, x % 10);
    x /= 10;
  }
  return mx;
}

void solve()
{
  cin >> la >> ra >> lb >> rb;
  lena = ra - la + 1, lenb = rb - lb + 1;
  if (max(lena, lenb) >= 10)
  {
    cout << 9 << endl;
    return;
  }
  int ans = 0;
  for (int i = la; i <= ra; i++)
  {
    for (int j = lb; j <= rb; j++)
    {
      ans = max(ans, get(i + j));
    }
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
