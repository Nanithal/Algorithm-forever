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
int a[10], b[10], k;
bool ok = false;

void dfs(int x, int idx, int cnt, int k)
{
  if (cnt > 18)
  {
    cout << "YES" << endl;
    b[1] += k;
    for (int i = 1; i <= 6; i++)
      cout << b[i] << ' ';
    cout << endl;
    ok = true;
    return;
  }
  if (x > 6)
    return;
  for (int i = idx; i; i--)
  {
    if (a[i] > k)
      continue;
    int pos = lower_bound(a + 1, a + 7, a[i] + 1) - a - 1;
    b[x] = a[i] + 1;
    dfs(x + 1, i, cnt + pos, k - a[i]);
    if (ok)
      return;
    b[x] = 1;
  }
}

void solve()
{
  for (int i = 1; i <= 6; i++)
    cin >> a[i], b[i] = 1;
  sort(a + 1, a + 7);
  cin >> k;
  k -= 6;
  dfs(1, 6, 0, k);
  if (!ok)
    cout << "NO" << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t = 1;
  while (t--)
    solve();
}