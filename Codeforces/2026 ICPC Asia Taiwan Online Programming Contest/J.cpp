#include<bits/stdc++.h>
using namespace std;
#define endl '\n'  //交互题删掉这个
#define fi first
#define se second
#define pii pair<int,int>
#define int long long
typedef long long ll;
typedef unsigned long long ull;

ll max(ll a,ll b){return a>b?a:b;}
ll min(ll a,ll b){return a<b?a:b;}
int n;

void solve(){
    cin>>n;
    if(n==1){
        cout<<1<<endl;return;
    }
    vector<int> v;
    int tmp=n;
    for(int i=0;(1LL<<i)<=n;i++){
        if((n>>i)&1)v.push_back(1LL<<i);
    }
    reverse(v.begin(),v.end());
    int ans=n;
    ans=min(ans,llabs(2*v[0]-n));
    ans=min(ans,llabs(v[0]-n));
    if(v.size()>=2)ans=min(ans,llabs(v[0]+v[1]-n));
    cout<<ans<<endl;
}


signed main(){
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);//交互题注释掉这个和上面的#define endl '\n'
    int t;
    cin>>t;
    while(t--)    solve();
}