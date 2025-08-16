#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define mod 1000000007
vector<int> parent, depth, edgeWeight,dist;
vector<vector<pair<int,int>>>adj;
int maxD=0;
vector<vector<int>> up, maxW, minW, xorW, sumW;

  int kthAncestor(int node,int k){
    for(int i=0;i<maxD;i++){
      if((1<<i)&k){
        node=up[i][node];
        if(node==-1)break;
      }
    }
    return node;
  }



  int LCA(int u,int v){
    if(depth[u]<depth[v])swap(u,v);

    while(depth[u]!=depth[v]){
      u=up[0][u];
    }

    if(v==u)return u;

    while(u !=v){
      u=up[0][u];
       v=up[0][v];
    }

    return u;
  }


  int LCAoptimised(int u,int v){

    if(depth[u]<depth[v])swap(u,v);

    int diff=depth[u]-depth[v];
    
    for(int i=maxD-1;i>=0;i--){
      if((diff>i)&1){
        u=up[i][u];
      }
    }

    if(u==v)return u;

    for(int j=maxD-1;j>=0;j--){
      if(up[j][u]!=-1 && up[j][u]!=up[j][v]){
      u=up[j][u];
      v=up[j][v];
      }
    }
    return parent[v];

  }


  int distBetween2Nodes(int u,int v){
    int lca=LCAoptimised(u,v);
    return dist[u]+dist[v]-2*dist[lca];
  }





void dfs(int node,int par){
  for(auto x:adj[node]){
    int it=x.first;
    int wt=x.second;
    if(it==par) continue; 
    parent[it]=node;
    depth[it]=depth[node]+1;
    edgeWeight[it]=wt;
    dist[it]=dist[node]+wt;
    dfs(it,node);
  }
}
//returns the XOR of edge weights on the path from node v up to its k-th ancestor.

int getXorToKthAncestor(int u,int k){
  int res=0;
  for(int j=0;j<maxD;j++){
    if((1<<j)&k){
      res^= xorW[j][u];
      u=up[j][u];

      if(u==-1)break;
    }
  }
  return res;
}
int XorBetween2Nodes(int u,int v){
  int lca=LCAoptimised(u,v);
  return getXorToKthAncestor(u,depth[u]-depth[lca]) ^ getXorToKthAncestor(v,depth[v]-depth[lca]);
}



void solve()
{
  int n,m;
  cin>>n>>m;
 
  adj.resize(n);



  for(int i=0;i<m;i++){
    int u,v,w;
    cin>>u>>v>>w;

    adj[u].push_back({v,w});
     adj[v].push_back({u,w});
  }

  parent.resize(n, -1);
  depth.resize(n, 0); 
  edgeWeight.resize(n, 0);
  dist.resize(n,0);
  
  dfs(0,-1);

maxD=floor(log2(n));
  
up.resize(maxD,vector<int>(n,-1));
maxW.resize(maxD,vector<int>(n,INT_MIN));
minW.resize(maxD,vector<int>(n,INT_MAX));
xorW.resize(maxD,vector<int>(n,0));
sumW.resize(maxD,vector<int>(n,0));



for(int i=0;i<n;i++){
  up[0][i]=parent[i];

  if(parent[i]!=-1){
    maxW[0][i]=edgeWeight[i];
     minW[0][i]=edgeWeight[i];
      xorW[0][i]=edgeWeight[i];
       sumW[0][i]=edgeWeight[i];
  }
}


for(int j=1;j<maxD;j++){
  for(int v=0;v<n;v++){
    if(up[j-1][v]!=-1){
      up[j][v]=up[j-1][up[j-1][v]];
      maxW[j][v]=max(maxW[j-1][v], maxW[j-1][up[j-1][v]]);
      minW[j][v]=min(minW[j-1][v], minW[j-1][up[j-1][v]]);
      xorW[j][v]=xorW[j-1][v] ^ xorW[j-1][up[j-1][v]];
      sumW[j][v]=sumW[j-1][v] + sumW[j-1][up[j-1][v]];
    }
  }
}


cout<<XorBetween2Nodes(1,2)<<endl; // Example usage of XorBetween2Nodes

/*
for(int j=0;j<maxD;j++){
  for(int v=0;v<n;v++){
    if(!j){
      up[j][v]=parent[v];
    }else if(up[j-1][v]!=-1){
      up[j][v]=up[j-1][up[j-1][v]];
    }
  }
}
*/



/**
 *     0
     /   \
    1     2
   / \   / \
  3   4 5   6

Weights:
0-1:4, 0-2:5, 1-3:3, 1-4:6, 2-5:7, 2-6:2

 */


  
}


  //Applications of binary lifting:
  //1. Finding the k-th ancestor of a node in a tree. 
  //2. Finding the Lowest Common Ancestor (LCA) of two nodes in a tree.
  //3. Finding the distance between two nodes in a tree.
     

  //Path Queries:
   //1) distance between two nodes.
   //2) Xor b/w two nodes.
   //3) Sum b/w two nodes.
   //4) Min/max b/w two nodes.
 
  



  int main() {
   int x=1;
      if(x)
      {
        freopen("input.txt", "r", stdin);  
        freopen("output.txt", "w", stdout);
      }
    int t;
    t=1;
      
   
    while(t--){
     solve();
    }

  }