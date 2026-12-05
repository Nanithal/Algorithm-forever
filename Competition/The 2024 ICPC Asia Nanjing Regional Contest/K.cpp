#include <bits/stdc++.h>
using namespace std;
#define pii pair<int, int>
#define int long long
#define fi first
#define se second
const int N = 1e5 + 5;
int n, m, k, w, a[N], b[N];

bool get(pii &seg, int x)
{
  int r = a[x], l = a[x] + 1 - k;
  int lidx = lower_bound(b, b + m + 2, a[x]) - b - 1;
  int ridx = upper_bound(b, b + m + 2, a[x]) - b;
  l = max(b[lidx] + 1, l);
  r = min(r, b[ridx] - k);
  if (l > r)
    return false;
  seg = {l, r};
  return true;
}

bool cmp(pii &a, pii &b)
{
  if (a.se != b.se)
    return a.se < b.se;
  return a.fi > b.fi;
}

bool check(vector<int> &ans, vector<pii> &seg)
{
  for (int i = 1; i <= n; i++)
  {
    int idx = lower_bound(ans.begin(), ans.end(), seg[i].fi) - ans.begin();
    if (idx == ans.size() || ans[idx] > seg[i].se)
      return false;
  }
  return true;
}

void solve()
{
  cin >> n >> m >> k >> w;
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i <= m; i++)
    cin >> b[i];
  sort(a + 1, a + n + 1);
  sort(b + 1, b + m + 1);
  b[m + 1] = w + 1;
  vector<pii> seg(n + 5);
  for (int i = 1; i <= n; i++)
  {
    if (!get(seg[i], i))
    {
      cout << -1 << endl;
      return;
    }
  }
  sort(seg.begin() + 1, seg.begin() + n + 1, cmp);
  vector<pii> s;
  int lst = seg[1].se, mx = seg[1].fi;
  for (int i = 1; i <= n; i++)
  {
    if (seg[i].fi > lst)
    {
      s.push_back({mx, lst});
      mx = seg[i].fi;
      lst = seg[i].se;
    }
    else
      mx = max(mx, seg[i].fi);
  }
  s.push_back({mx, lst});
  vector<int> ans;
  reverse(s.begin(), s.end());
  ans.push_back(s[0].se);
  for (int i = 1; i < s.size(); i++)
  {
    ans.push_back(min(ans.back() - k, s[i].se));
  }
  reverse(ans.begin(), ans.end());
  if (!check(ans, seg))
  {
    cout << -1 << endl;
    return;
  }
  cout << ans.size() << endl;
  for (auto &p : ans)
    cout << p << ' ';
  cout << endl;
}

signed main()
{
  int t;
  cin >> t;
  while (t--)
    solve();
}
