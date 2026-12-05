#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;

ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}

int n;

void solve()
{
  cin >> n;
  if (n & 1)
  {
    cout << -1 << endl;
    return;
  }
  cout << 1 << ' ' << -1 << ' ' << n / 2 << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t = 1;
  while (t--)
    solve();
}