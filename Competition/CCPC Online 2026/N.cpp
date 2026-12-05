#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
// #define int long long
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
int n, m, hh, mm;
void solve()
{
  cin >> n >> m;
  scanf("%02d:%02d", &hh, &mm);
  int tim = hh * 60 + mm;
  if (m >= 50 || 5 * m >= n || tim >= 240)
    cout << "YES" << endl;
  else
    cout << "NO" << endl;
}

signed main()
{
  // std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--)
    solve();
}