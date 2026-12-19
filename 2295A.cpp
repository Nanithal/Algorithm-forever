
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
  cin >> n;
  int ans = INF;
  for (int i = 1; i <= n; i++)
  {
    int a;
    cin >> a;
    if (a % 3 == 1 || a % 3 == 0)
      ans = min(ans, a);
  }
  if (ans != INF)
    cout << ans << endl;
  else
    cout << -1 << endl;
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
