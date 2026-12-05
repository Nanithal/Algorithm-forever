#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;

const int N = 1e5 + 10;
const int Q = 2e5 + 10;

struct Node
{
  ll id, score;
  bool operator<(const Node &other)
  {
    if (score == other.score)
    {
      return id < other.id;
    }
    return score > other.score;
  }
};

void solve()
{
  ll n, m, q;
  cin >> n >> m >> q;

  ll state = 0;
  vector<Node> scores(m + 1);

  for (int i = 1; i <= m; ++i)
  {
    scores[i].id = i;
    scores[i].score = 0;
  }

  ll score = m;
  vector<bool> ingame(m + 1, true);
  queue<ll> qa;

  while (q--)
  {

    ll type, id, x;
    cin >> type;

    if (type == 1)
    {
      cin >> x;
      state = x;
      score = m;
      while (!qa.empty())
      {
        int f = qa.front();
        qa.pop();
        ingame[f] = true;
      }
    }
    else if (type == 2)
    {
      cin >> id >> x;
      if (state != x || !ingame[id])
        continue;
      scores[id].score += score--;
      ingame[id] = false;
      qa.push(id);
    }
    else if (type == 3)
    {
      cin >> id >> x;
      if (state != x || !ingame[id])
        continue;
      ingame[id] = false;
      qa.push(id);
    }
  }

  sort(scores.begin() + 1, scores.end());

  for (int i = 1; i <= m; ++i)
  {
    cout << scores[i].id << ' ' << scores[i].score << endl;
  }
}

int main()
{
  ios_base::sync_with_stdio(0);
  cin.tie(0);

  int _ = 1;
  cin >> _;
  while (_--)
    solve();

  return 0;
}
