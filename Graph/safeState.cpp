class Solution {
bool dfsCheck(int node, vector<vector<int>>& adj, vector<int>& vis, vector<int>& pathVis, vector<int>& check){
    //mark as vis nd pathVis, abhi dont know safe h ya nhi hence 0
    vis[node] = 1;
    pathVis[node] = 1;
    check[node] = 0;
    //go on neighbours check them for cycle
    //if cycle, then means not safe therefore chekc 0 hi rhega and simply return, never unmark in pathVis
    for (auto it: adj[node]){
        //if not vis, call dfs
        if (!vis[it]){
            if (dfsCheck(it, adj, vis, pathVis, check) == true){ //agr ye call future me T de, mtlb cycke hence not safe
                check[node] = 0;
                return true;
            }
        }
        else if (pathVis[it]){ //mtlb same path me aa rha h, vis yes, pathVis, hence cant be safe
            check[node] = 0;
            return true;
        }
    }
    //yha tk aa gye, mean no cycle, therefore chekc the node and unmark in pathVis
    check[node] = 1;
    pathVis[node] = 0;
    return false;
}

public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        //need an adj list
        int n = graph.size();
        vector<vector<int>> adj(n);
        for (int i = 0; i < n; i++){
            for (auto it: graph[i]){
                adj[i].push_back(it);
            }
        }

        //make vis, pathVis and check array
        vector<int> vis(n, 0);
        vector<int> pathVis(n, 0);
        vector<int> check(n, 0);

        //run loop for components
        for (int i = 0; i < n; i++){
            if (!vis[i]){
                dfsCheck(i, adj, vis, pathVis, check);
            }
        }

        //ab hmari check array me vo node marked h vo safe h, store in a vector
        vector<int> safeNodes;
        for (int i = 0; i < n; i++){
            //if check is 1 then add
            if (check[i]){
                safeNodes.push_back(i);
            }
        }

        return safeNodes;
    }
};

//why passing adj as ref? kyuki varna adj bar bar copy hoei hence TLE error