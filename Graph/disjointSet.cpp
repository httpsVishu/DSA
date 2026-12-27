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