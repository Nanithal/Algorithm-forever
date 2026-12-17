
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

ll x[N], y[N];
ll dp[N][2];

void solve()
{
  int n;
  cin >> n;
  for (int i = 1; i <= n; i++)
    cin >> x[i];
  for (int i = 1; i <= n; i++)
    cin >> y[i];
  dp[n + 1][0] = dp[n + 1][1] = 0;
  for (int i = n; i >= 1; i--)
  {
    dp[i][0] = max(x[i] - y[i] + dp[i + 1][0], dp[i + 1][1]);
    dp[i][1] = min(y[i] - x[i] + dp[i + 1][1], dp[i + 1][0]);
  }
  if (dp[1][0] > 0)
    cout << "Sunny\n";
  else if (dp[1][0] == 0)
    cout << "Draw\n";
  else
    cout << "Aubrey\n";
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
