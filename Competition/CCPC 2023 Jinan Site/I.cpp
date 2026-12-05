#include <bits/stdc++.h>
using namespace std;

void solve()
{
  int n;
  cin >> n;
  vector<int> a(n + 5);
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  vector<pair<int, int>> ans;
  int idx = 1;
  for (int i = 1; i <= n; i++)
  {
    idx = max(idx, i);
    for (int j = n; j >= idx; j--)
    {
      if (a[j] < a[i])
      {
        ans.push_back({i, j});
        idx = j;
        sort(a.begin() + i, a.begin() + j + 1);
        break;
      }
    }
  }
  cout << ans.size() << endl;
  for (auto &p : ans)
    cout << p.first << ' ' << p.second << endl;
}

int main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
  return 0;
}