#include <bits/stdc++.h>
using namespace std;
#define int long long
#define fi first
#define se second
typedef long long ll;
const string A = "Menji", B = "Bot";
int n;

void solve()
{
  cin >> n;
  vector<int> a(2 * n + 5);
  for (int i = 1; i <= 2 * n; i++)
    cin >> a[i];
  sort(a.begin() + 1, a.begin() + 2 * n + 1);
  int cnt = 0, val = 0;
  vector<int> b;
  for (int i = 1; i <= 2 * n; i++)
  {
    if (i < 2 * n && a[i] == a[i + 1])
    {
      val ^= a[i], i++;
    }
    else
      cnt++, b.push_back(a[i]);
  }
  if (b.empty())
  {
    if (val == 0)
      cout << A << endl;
    else
      cout << B << endl;
  }
  else if (b.size() <= 2)
  {
    for (auto &p : b)
    {
      if (p == val)
      {
        cout << A << endl;
        return;
      }
    }
    cout << B << endl;
    return;
  }
  else
    cout << B << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t = 1;
  cin >> t;
  while (t--)
    solve();
}
