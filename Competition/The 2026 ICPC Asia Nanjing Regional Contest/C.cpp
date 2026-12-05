#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

void solve()
{
  int n, m, k;
  cin >> n >> m >> k;
  int f1 = 0, f2 = 0, f3 = 0, f4 = 0;
  bool ok = true;
  while (k--)
  {
    int x, y, h;
    cin >> x >> y >> h;
    bool v = false;
    if (x == 1 && y == 1)
    {
      f1++;
      v = true;
    }
    if (x == 1 && y == m)
    {
      f2++;
      v = true;
    }
    if (x == n && y == 1)
    {
      f3++;
      v = true;
    }
    if (x == n && y == m)
    {
      f4++;
      v = true;
    }
    if (!v)
    {
      ok = false;
    }
  }

  if (!ok)
  {
    cout << -1 << endl;
    return;
  }

  if (n == 1 || m == 1)
  {
    if (n == 1 && m == 1)
    {
      cout << 0 << endl;
    }
    else if (n == 1)
    {
      cout << abs(f1 - f2) << endl;
    }
    else
    {
      cout << abs(f1 - f3) << endl;
    }
    return;
  }

  cout << abs(f1 - f4) + abs(f2 - f3) << endl;
}

int main()
{
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  int _ = 1;
  cin >> _;
  while (_--)
    solve();

  return 0;
}
