
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

void solve()
{
  int n;
  ll k, p;
  cin >> n >> k >> p;
  vector<ll> a(n + 1), pre(n + 1);
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  sort(a.begin() + 1, a.end());
  for (int i = 1; i <= n; i++)
  {
    pre[i] = pre[i - 1] + a[i];
  }
  ll ans = 0;
  for (int i = 1; i <= n; i += k)
  {
    if (i + k - 1 <= n && pre[i + k - 1] - pre[i - 1] < p)
      ans += p;
    else
    {
      ans += pre[n] - pre[i - 1];
      break;
    }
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
