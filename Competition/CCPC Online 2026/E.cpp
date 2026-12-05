#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 2e5 + 5;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
const ull base = 599;
ull Pow[N];
int n;

void build()
{
  Pow[0] = 1;
  for (int i = 1; i < N; i++)
    Pow[i] = Pow[i - 1] * base;
}

void solve()
{
  cin >> n;
  vector<vector<int>> p(4, vector<int>(n + 5));
  for (int i = 1; i <= 3; i++)
  {
    for (int j = 1; j <= n; j++)
      cin >> p[i][j];
  }
  ull pre1 = 0, pre2 = 0, pre3 = 0;
  int ans = 0;
  for (int i = 1; i <= n; i++)
  {
    pre1 += Pow[p[1][i]];
    pre2 += Pow[p[2][i]];
    pre3 += Pow[p[3][i]];
    if (pre1 == pre2 || pre2 == pre3 || pre3 == pre1)
      ans++;
  }
  cout << ans << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  build();
  int t;
  cin >> t;
  while (t--)
    solve();
}