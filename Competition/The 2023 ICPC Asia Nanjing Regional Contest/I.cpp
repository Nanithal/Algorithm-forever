#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int, int>
#define fi first
#define se second
int n, m;

bool check(int lst_idx, int lst_val, int idx, int val)
{
  if (val == lst_val + idx - lst_idx)
    return true;
  return val >= 0 && val <= idx - lst_idx - 1;
}

void solve()
{
  cin >> n >> m;
  map<int, int> vis, v;
  v[0] = 0;
  bool ok = true;
  vector<pii> p(1);
  p[0] = {0, 0};
  for (int i = 1; i <= m; i++)
  {
    int a, b;
    cin >> a >> b;
    if (vis[a] && v[a] != b)
      ok = false;
    if (!vis[a])
    {
      vis[a] = 1;
      v[a] = b;
      p.push_back({a, b});
    }
  }
  sort(p.begin(), p.end());
  if (!ok)
  {
    cout << "No" << endl;
    return;
  }
  int sz = p.size() - 1;
  for (int i = 1; i <= sz; i++)
  {
    if (!check(p[i - 1].fi, p[i - 1].se, p[i].fi, p[i].se))
    {
      cout << "No" << endl;
      return;
    }
  }
  cout << "Yes" << endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}