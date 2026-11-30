//wrong solution

class Solution {
  private:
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
        for (int i = 0; i < V; i++){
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
    
  public:
    string findOrder(vector<string> &words) {
        //make adj list
        int n = words.size();
        vector<int> adj[n];
        
        //go over the dictionary
        for (int i = 0; i < n-1; i++){
            //as hm har word ko uske next se dkeh rhe h hence go till last second
            string s1 = words[i];
            string s2 = words[i+1];
            //jiski len kam, utne se dekhenge
            int len = min(s1.size(), s2.size());
            for (int ptr = 0; ptr < len; ptr++){
                //jab we get non equal letter
                if (s1[ptr] != s2[ptr]){
                    //means there is an edge s1[ptr] -> s2[ptr]
                    adj[s1[ptr] - 'a'].push_back(s2[ptr] - 'a');
                    break;
                }
            }
        }
        
        //grah ban gya, no do toposort
        vector<int> topo = topoSort(26, adj);
        
        //need to return a string
        string s = "";
        for (auto it: topo){
            s += char(it + 'a');
        }
        
        return s;
    }
};