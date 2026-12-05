#include <bits/stdc++.h>
using namespace std;
#define int long long
const int inf = 1e17;
int n;

bool check(vector<int> &a)
{
  int res1 = 0, res2 = a[1] * a[2 * n];
  for (int i = 1; i <= 2 * n; i += 2)
    res1 += a[i] * a[i + 1];
  for (int i = 2; i < 2 * n; i += 2)
    res2 *= (a[i] + a[i + 1]);
  return res1 == res2 && res1 != 0;
}

void solve()
{
  cin >> n;
  vector<int> a(2 * n + 5);
  if (n & 1)
  {
    a[1] = 1;
    a[2] = -2;
    int x = 2;
    for (int i = 3; i <= 2 * n; i++)
    {
      if (i & 1)
        a[i] = -2 / a[i - 1];
      else
        a[i] = x / a[i - 1], x = -x;
    }
  }
  else
  {
    a[1] = 1;
    int x = -2;
    if (n / 2 & 1)
    {
      a[2] = -2, a[2 * n] = 1, x = 2;
    }
    else
      a[2] = 2, a[2 * n] = -1, x = -2;
    for (int i = 3; i < 2 * n; i++)
    {
      if (i & 1)
        a[i] = -2 / a[i - 1];
      else
        a[i] = x / a[i - 1], x = -x;
    }
  }
  for (int i = 1; i <= 2 * n; i++)
    cout << a[i] << ' ';
  cout << endl;
  // if(check(a))cout<<"YES"<<endl;
  // else cout<<"NO"<<endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
};
