// 交错和

#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;

int a[N];

void solve()
{
  int n;
  cin >> n;

  for (int i = 1; i <= n; i++)
  {
    cin >> a[i];

    if (i % 2 == 0)
      a[i] = -a[i];
  }

  sort(a + 1, a + n + 1);

  ll ans = 0;

  for (int i = 1; i <= n; i++)
  {
    if (i <= n / 2)
      ans -= a[i];
    else
      ans += a[i];
  }

  cout << ans << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);

  int t = 1;
  cin >> t;

  while (t--)
  {
    solve();
  }

  return 0;
}