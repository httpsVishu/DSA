class Solution{
    public: 
        vector<int> topoSort(int V, vector<int> adj[]){
            //create indegree array
            vector<int> indegree(V, 0);
            for (int i = 0; i < V; i++){
                for (auto it: adj[i]){
                    //i -> it
                    indegree[it]++;
                }
            }

            //push all nodes with indegree 0 in queue
            queue<int> q;
            for (int i =0; i < V; i++){
                if (!indegree[i]){
                    q.push(i);
                }
            }

            //now queue has all nodes wiht indegree 0
            vector<int> topo;
            while (!q.empty()){
                int node = q.front();
                q.pop();
                //store the node in topo
                topo.push_back(node);
                //go thrpugh node's neighbour
                for (auto it: adj[node]){
                    //as node is popped, reduce indegree of neighbour
                    indegree[it]--;
                    //if indegree becomes 0, push in queue
                    if (!indegree[it]){
                        q.push(it);
                    }
                }
            }

            return topo;
        }
}

//using Kahn's algorithm