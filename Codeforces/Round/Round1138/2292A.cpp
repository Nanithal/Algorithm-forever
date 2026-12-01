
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
  int l, a, b;
  cin >> l >> a >> b;
  vector<int> sa1(l), sa2(l);
  for (int i = 0; sa1[i % l] == 0; i += a)
  {
    sa1[i % l]++;
  }
  for (int i = 0; sa2[i % l] == 0; i += b)
  {
    sa2[i % l]++;
  }
  int ans = 0;
  for (int i = 0; i < l; i++)
  {
    if (sa1[i] + sa2[i] == 2)
      ans++;
  }
  cout << ans << endl;
}

int main()
{
  ios::sync_with_stdio(0);
  cin.tie(0);
  int t = 1;
  cin >> t;
  while (t--)
  {
    solve();
  }
  return 0;
}
