class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        //create an adj list
        vector<vector<int>> adj(numCourses);
        for (auto it: prerequisites){
            adj[it[1]].push_back(it[0]);
        }

        //run topo sort
        //create indegree vector
        vector<int> indegree(numCourses, 0);
        //for all components, find indegree for all vertices
        for (int i = 0; i < numCourses; i++){
            //hr courses ka neighbour
            for (auto it: adj[i]){
                //it is a nieghbour of i, means i -> it
                indegree[it]++;
            }
        }

        //put all nodes wiht ind = 0 in queue
        queue<int> q;
        for (int i = 0; i < numCourses; i++){
            if (!indegree[i]){
                q.push(i);
            }
        }

        vector<int> topo;
        while (!q.empty()){
            int node = q.front();
            q.pop();
            //push node in topo
            topo.push_back(node);
            //go to that node neighbour
            for (auto it: adj[node]){
                //as node is removed, uske neighbout ki indegree reduce kro
                indegree[it]--;
                //if it becomes 0, push in queue
                if (!indegree[it]) q.push(it);
            }
        }

        //now topo has our courses, if not equal to total courses, means some cant be scheduled due to dependency
        if (topo.size() == numCourses) return true;
        return false;
    }
};

// [x,y] mtlb y phle hona chiaye x ke means y -> x

//in give mat
//[ [_ , _]
//  [_ , _],
//  [_ , _]]

//means 1th index wale ko 0th se map kro