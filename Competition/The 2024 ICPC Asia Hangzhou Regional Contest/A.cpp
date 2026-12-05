#include <bits/stdc++.h>
using namespace std;
#define endl '\n'
#define fi first
#define se second
#define pii pair<int, int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;
const int N = 35;
ll max(ll a, ll b)
{
  return a > b ? a : b;
}
ll min(ll a, ll b)
{
  return a < b ? a : b;
}
string s1, s2, s3;
int p[N];

int find(int x)
{
  if (x != p[x])
    p[x] = find(p[x]);
  return p[x];
}

void solve()
{
  cin >> s1 >> s2 >> s3;
  map<char, int> mp;
  for (int i = 1; i <= 26; i++)
    p[i] = i;
  if (s1.length() != s2.length())
  {
    cout << "NO" << endl;
    return;
  }
  int len = s1.length();
  for (int i = 0; i < len; i++)
  {
    int x = s1[i] - 'a' + 1, y = s2[i] - 'a' + 1;
    int px = find(x), py = find(y);
    if (px != py)
      p[px] = py;
  }
  if (s1.length() != s3.length())
  {
    cout << "YES" << endl;
    return;
  }
  for (int i = 0; i < len; i++)
  {
    int x = s1[i] - 'a' + 1, y = s3[i] - 'a' + 1;
    int px = find(x), py = find(y);
    if (px != py)
    {
      cout << "YES" << endl;
      return;
    }
  }
  cout << "NO" << endl;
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