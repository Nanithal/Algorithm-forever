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
int n, ans = 0;
map<int, int> vis;

void get(int x, int y)
{
  if (!vis[x])
    ans++, vis[x] = 1;
  if (!vis[y])
    ans++, vis[y] = 1;
  set<int> s;
  vector<int> v = {x, y};
  s.insert(x), s.insert(y);
  while (1)
  {
    bool ok = false;
    vector<int> tmp;
    for (int i = 0; i < v.size(); i++)
    {
      for (int j = i + 1; j < v.size(); j++)
      {
        int val = (v[i] & v[j]);
        if (!s.count(val))
        {
          s.insert(val);
          ok = true;
          tmp.push_back(val);
        }
        val = (v[i] ^ v[j]);
        if (!s.count(val))
        {
          s.insert(val);
          ok = true;
          tmp.push_back(val);
        }
        val = (v[i] | v[j]);
        if (!s.count(val))
        {
          s.insert(val);
          ok = true;
          tmp.push_back(val);
        }
      }
    }
    if (!ok)
      break;
    for (auto &p : tmp)
      v.push_back(p);
  }
  for (auto &p : v)
  {
    if (!vis[p])
      ans++, vis[p] = 1;
  }
}

void solve()
{
  cin >> n;
  vector<int> a(n + 5);
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  for (int i = 1; i < n; i++)
  {
    get(a[i], a[i + 1]);
  }
  cout << ans << endl;
}

signed main()
{
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int t = 1;
  while (t--)
    solve();
}