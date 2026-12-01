
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

void solve()
{
  int n, m, a, b;
  cin >> n >> m;
  vector<int> sa(n + 1);
  for (int i = 1; i <= m; i++)
  {
    cin >> a >> b;
    sa[a]++;
    sa[b]++;
  }
  for (int i = 1; i <= n; i++)
    cout << sa[i] << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  int t = 1;
  // cin >> t;
  while (t--)
  {
    solve();
  }
  return 0;
}
