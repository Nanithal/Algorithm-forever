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
string s;

void solve()
{
  cin >> s;
  s = ' ' + s;
  int n = s.length() - 1;
  vector<pii> seg(1);
  for (int i = 1; i <= n; i++)
  {
    if (s[i] != '>')
      continue;
    int j = i;
    while (j <= n && s[j] == s[i])
      j++;
    seg.push_back({i, j - 1});
    i = j - 1;
  }
  int m = seg.size() - 1;
  if (seg[m].se - seg[m].fi + 1 < 3 || m <= 1 || s[n] == '-' || s[1] == '-')
  {
    cout << "No" << endl;
    return;
  }
  vector<pii> ans;
  for (int i = seg[m].se; i >= seg[m].fi;)
  {
    if (i - 2 < seg[m].fi)
    {
      ans.push_back({1, seg[m].fi + 2});
      break;
    }
    else
      ans.push_back({1, i});
    i -= 3;
  }
  int x = seg[m].fi + 2;
  for (int i = seg[1].fi + 1; i <= seg[1].se; i++)
    ans.push_back({i, x - i + 1});
  for (int i = 2; i < m; i++)
  {
    for (int j = seg[i].fi; j <= seg[i].se; j++)
      ans.push_back({j, x - j + 1});
  }
  cout << "Yes" << ' ' << ans.size() << endl;
  for (auto &p : ans)
    cout << p.fi << " " << p.se << endl;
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