
#include <bits/stdc++.h>

#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 2e5 + 1;
const int INF = 0x3f3f3f3f;
const ll INFF = 0x3f3f3f3f3f3f3f3f;

ll a[N];

void solve()
{
  ll n, x;
  cin >> n >> x;
  for (int i = 1; i <= n; i++)
    cin >> a[i];
  ll before;
  before = a[1];
  vector<char> ans;
  ans.push_back('-');
  for (int i = 2; i <= n; i++)
  {
    if (a[i] >= before)
    {
      ans.push_back('-');
      before = a[i];
    }
    else if (a[i] == 1)
    {
      if (a[i] * x >= before)
      {
        ans.push_back('*');
        before = a[i] * x;
      }
      else if (a[i] + x >= before)
      {
        ans.push_back('+');
        before = a[i] + x;
      }
      else
      {
        cout << -1 << endl;
        return;
      }
    }
    else
    {
      if (a[i] + x >= before)
      {
        ans.push_back('+');
        before = a[i] + x;
      }
      else if (a[i] * x >= before)
      {
        ans.push_back('*');
        before = a[i] * x;
      }
      else
      {
        cout << -1 << endl;
        return;
      }
    }
  }
  for (auto c : ans)
    cout << c;
  cout << endl;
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
