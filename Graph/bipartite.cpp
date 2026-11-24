class Solution {
private:
    bool dfs(int start, int col, vector<int>& color, vector<vector<int>>& adj){
        //mark as color
        color[start] = col;
        //now go to its neighbour
        for (auto it: adj[start]){
            //if not colored
            if (color[it] == -1){
                //call dfs at that element and mark as opp col
                if (dfs(it, !col, color, adj) == false) return false;
            }
            else if (color[it] == color[start]){ //means already got colored
                return false;
            }
        }
        return true;
    }

public:
    bool isBipartite(vector<vector<int>>& graph) {
        //need an adj list
        int n = graph.size();
        vector<vector<int>> adj(n);
        for (int i = 0; i < n; i++){
            for (auto it: graph[i]){
                adj[i].push_back(it);
            }
        }

        //make a color array
        vector<int> color(n, -1);

        //traverse on all components
        for (int i = 0; i < n; i++){
            //if uncolored
            if (color[i] == -1){
                if (dfs(i, 0, color, adj) == false){  //ith el pe dfs call, use 0 color krdo
                    return false;
                }
            }
        }
        return true;
    }
};

//graph given tha bas, usse phle adj list banai, then color array li and started coloring  them