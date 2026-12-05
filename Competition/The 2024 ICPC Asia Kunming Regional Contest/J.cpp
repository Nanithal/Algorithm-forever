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
int n;
string s;

void solve()
{
  cin >> n >> s;
  vector<int> p(n + 5);
  int cnt = 0;
  for (int i = 1; i <= n; i++)
    cin >> p[i], cnt += (p[i] != i);
  if (n == 2)
  {
    cout << "Alice" << endl;
    return;
  }
  if (n == 3 && cnt == n && s == "Bob")
    cout << "Alice" << endl;
  else if (cnt <= 2 && s == "Alice")
    cout << "Alice" << endl;
  else
    cout << "Bob" << endl;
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