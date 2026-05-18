// dijkstra
#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define state pair<int,int>
#define f first 
#define s second
 
int n,m;

void solve(){
    cin>>n>>m;
    
    vector<vector<state>>adj(n+1);

    for(int i=0; i<m; i++){
        int u,v,w;

        cin>>u>>v>>w;

        adj[u].push_back({v,w});
    }

    vector<int>dis(n+1,1e15);

    vector<bool>vis(n+1,false);

    priority_queue<state,vector<state>>pq;

    pq.push({0,1});
    dis[1] = 0;


    while(!pq.empty()){
        auto p = pq.top();

        pq.pop();

        if(vis[p.second]) continue;
        vis[p.second] = true;

        for(auto ne : adj[p.second]){
            int val = (-1LL*p.first)+ne.second;
            if(dis[ne.first] > val){
                dis[ne.first] = val;
                pq.push({-1LL*dis[ne.first],ne.first});
            }
        }
    }

    for(int i=1; i<=n; i++) cout<<dis[i]<<" ";
    cout<<endl;

    
 
    
}
signed main(){
 
    // int t;
 
    // cin>>t;
 
    // while(t--){
        solve();
    // }
 
 
    
}