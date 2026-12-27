class DisjointSet{
    public:
        vector<int> parent, rank, size;

        DisjointSet(int n){
            //initialise arrays
            rank.resize(n+1, 0);
            parent.resize(n+1);
            size.resize(n+1);
            for (int i = 0; i <= n; i++){
                parent[i] = i;
                size[i] = 1;
            }
        }

        int findPar(int node){
            //base case
            if (node == parent[node]) return node;
            return (parent[node] = findPar(parent[node]));  //path compression
        }

        void unionByRank(int u, int v){
            //node k ultimate parent nikalo
            int up_u = findPar(u);
            int up_v = findPar(v);
            //agar same parent h means already same comp, just return
            if (up_u == up_v) return;
            //ab jo jyada rank h uspe lgao
            if (rank[up_u] < rank[up_v]){
                parent[up_u] = up_v;
                //rank dont increase as chota bade pe lg rha h
            } else if (rank[up_v] < rank[up_u]){
                parent[up_v] = up_u;
            } else{
                //same rank h to kisi ko kisi pe lga do bu rank will increase by 1
                parent[up_v] = up_u;
                rank[up_u]++;
            }
        }

        void unionBySize(int u, int v){
            //node k ultimate parent nikalo
            int up_u = findPar(u);
            int up_v = findPar(v);
            //agar same parent h means already same comp, just return
            if (up_u == up_v) return;
            //ab jo jyada size h uspe lgao
            if (size[up_u] < size[up_v]){
                parent[up_u] = up_v;
                size[up_v] += size[up_u];
            } else{
                parent[up_v] = up_u;
                size[up_u] += size[up_v];
            }
        }
};

class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        DisjointSet ds(n);
        //jo jo node alg component h, unhe merge krte jao edge ke basis pe, agar phle se connected, count as extra
        int extraEdge = 0;
        for (auto it: connections){
            int u = it[0];
            int v = it[1];
            //chekc ultimate parent
            if (ds.findPar(u) == ds.findPar(v)){
                //means same component hence extra edge
                extraEdge++;
            }
            else{
                //merge them
                ds.unionBySize(u,v);
            }
        }
        //we got extra edges kitni h and nodes connected
        //find no of ultimate parents
        int noOfPar = 0;
        for (int i = 0; i < n; i++){
            //jiska parent node khud hi ho, that is the boss
            if (ds.parent[i] == i){
                noOfPar++;
            }
        }
        int ans = noOfPar - 1;  //ans is jitne compoenents h usme se 1 kam, as for n comp, we need n-1 edges
        //agr extra edges jyada ya equal h no of par se, tbhi its possible
        if (extraEdge >= ans) return ans;
        return -1;
    }
};