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
int n, m;

void solve()
{
  cin >> n >> m;
  vector<int> a(n + 5), b(m + 5);
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= m; i++)
    cin >> b[i];
  sort(a.begin() + 1, a.begin() + n + 1);
  sort(b.begin() + 1, b.begin() + m + 1);
  int cnt = 0;
  for (int i = 1; i <= n; i++)
  {
    if (a[i] > 1)
      cnt++;
  }
  cnt += (a[1] == 1);
  int k = 0, aidx = 1, bidx = 1;
  while (bidx <= m)
  {
    while (aidx <= n && a[aidx] - 1 <= k)
      k++, aidx++;
    if (bidx <= m && b[bidx] > k + cnt)
    {
      cout << "No" << endl;
      return;
    }
    if (bidx <= m && b[bidx] <= k + cnt)
    {
      cnt -= max(0, b[bidx] - k);
      k++;
      bidx++;
    }
  }
  cout << "Yes" << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--)
    solve();
}