#include <bits/stdc++.h>
using namespace std;
#define int long long
const string A = "Alice", B = "Bob";
int l, r;

void solve()
{
  cin >> l >> r;
  int len = (r - l + 1);
  if (l & 1)
  {
    if (2 * l <= r)
      cout << A << endl;
    else if (len & 1)
      cout << A << endl;
    else
      cout << B << endl;
  }
  else
  {
    if (2 * (l + 1) <= r)
      cout << B << endl;
    else if (len & 1)
      cout << A << endl;
    else
      cout << B << endl;
  }
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}