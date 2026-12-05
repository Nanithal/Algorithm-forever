#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const double pi = 3.1415926535;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
int n, k;

double max(double a, double b)
{
  return a > b ? a : b;
}

double get(int x, int y)
{
  double res = atan2(y, x);
  if (res < 0)
    res += 2 * pi;
  return res;
}

void solve()
{
  cin >> n >> k;
  vector<double> a(1);
  for (int i = 1; i <= n; i++)
  {
    int x, y;
    cin >> x >> y;
    double res = get(x, y);
    a.push_back(res);
    res += 2 * pi;
    a.push_back(res);
  }
  sort(a.begin() + 1, a.end());
  if (n == k)
  {
    printf("%.10f\n", 2 * pi);
    return;
  }
  double ans = 0;
  for (int i = 1; i <= n; i++)
  {
    ans = max(ans, a[i + k] - a[i]);
  }
  printf("%.10f\n", ans);
}

signed main()
{
  // std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
  int t;
  cin >> t;
  while (t--)
    solve();
}