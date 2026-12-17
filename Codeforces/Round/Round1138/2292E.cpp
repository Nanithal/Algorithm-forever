
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

ll mi[31];

void init()
{
  mi[0] = 1;
  for (int i = 1; i <= 33; i++)
  {
    mi[i] = mi[i - 1] * 2;
  }
}

void solve()
{
  ll a, x, k;
  cin >> a >> x >> k;

  auto check = [&](ll mid) -> bool
  {
    ll num_c = mid % (k + 1), num_b = k + 1 - num_c, b = mid / (k + 1),
       c = b + 1;
    return a + x * mid > num_c * (mi[c] - 1) + num_b * (mi[b] - 1);
  };
  ll l = 1, r = 30 * (k + 1);
  while (l < r)
  {
    ll mid = l + ((r - l + 1) >> 1);
    if (check(mid))
      l = mid;
    else
      r = mid - 1;
  }
  cout << a + x * l << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);

  init();

  int t = 1;
  cin >> t;
  while (t--)
  {
    solve();
  }
  return 0;
}
