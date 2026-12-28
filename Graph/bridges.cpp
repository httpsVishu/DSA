#pragma GCC optimize("Ofast")
#pragma GCC target("avx,avx2,fma")

class Solution {
private:
    void dfs(int node, vector<int>&vis, vector<vector<int>>& adj, int u, int v){
        //mark kro
        vis[node] = 1;
        //go to its neighbour
        for (auto it: adj[node]){
            //agar node --- it,  inme se kuch bhi u ya v huye, skip them
            if ((node == u && it == v) || (node == v && it == u)) continue;
            //nhi to agar inka neighbour vis nhi h to vis that
            if (!vis[it]){
                dfs(it, vis, adj, u, v);
            }
        }
    }

    int countComp(int n, vector<vector<int>>& adj, int u, int v){
        int cnt = 0;
        //visited array banalo
        vector<int> vis(n, 0);
        //go over all nodes, aagr vis nhi h to cnt increase kro and dfs call kro
        for (int i = 0; i < n; i++){
            if (!vis[i]){ //mtlb a part of new component
                cnt++;
                //isse lgte jitne nodes ho try to visit them
                dfs(i, vis, adj, u, v);
            }
        }
        return cnt;
    }

public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        //make adj list (undirected), only needed for dfs
        vector<vector<int>> adj(n);
        for (auto it: connections){
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }
        //find original no of components in graph
        int original = countComp(n, adj, -1, -1);
        vector<vector<int>> critical;
        //go over all edges, remove ith and calculate no of comp
        for (auto it: connections){
            //access the edge
            int u = it[0];
            int v = it[1];
            //count new components without this edge
            int newComp = countComp(n, adj, u, v);
            if (newComp > original){
                critical.push_back({u, v});
            }
        }
        return critical;
    }
};

//a bridge is that edge on whose removal we get multiple compoenents
//approach: find original noOfComp, then 1 1 krke edge hatate jao and keep checking noOfComp, if greater, then push in ans 

//tc: e(v+e)

// this is a leetcode hard, could not understand tarjan which does in (v+e)
//used brute force which takes e*(v+e)
//submitted tarjan using ai on lc