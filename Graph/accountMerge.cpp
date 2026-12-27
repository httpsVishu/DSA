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
    vector<vector<string>> accountsMerge(vector<vector<string>>& details) {
        //emails me traverse karo and map email to index in which they appear in accounts
        //agar overalap ho to union those 2 index
        int n = details.size();
        DisjointSet ds(n);
        unordered_map<string, int> mpp;
        //traverse in details
        for (int i = 0; i < n; i++){
            for (int j = 1; j < details[i].size(); j++){  //email start from 1st
                //access mail
                string mail = details[i][j];
                //agar map me nhi h to add kro
                if (mpp.find(mail) ==  mpp.end()){
                    mpp[mail] = i;
                }
                else{
                    //mtlb map me already h to dont add, bas merge krdo
                    ds.unionBySize(i, mpp[mail]); //{current index, jha phle aa rkha}
                }
            }
        }
        //all emails and index got mapped
        //ab list ne index pe un mails ko add krte rho
        //index hmesha ultimate parent wlaa use hoga
        vector<string> mergedMail[n];
        for (auto it: mpp){
            string mail = it.first;
            int node = ds.findPar(it.second); //jo index h, uska ultimate parent lo taki similar wale same me aaye
            mergedMail[node].push_back(mail);
        }

        //need ans in sorted form with name of person in starting
        vector<vector<string>> ans;
        for (int i = 0; i < n; i++){
            //some index can have no emails so dont add them in ans as vo merge ho gye honge
            if (mergedMail[i].size() == 0) continue;
            //else phle sort kro
            sort(mergedMail[i].begin(), mergedMail[i].end());
            //ek temp vector lelo usme name add kro, sare el and then push in ans
            vector<string> temp;
            temp.push_back(details[i][0]);
            for (auto it: mergedMail[i]){
                temp.push_back(it);
            }
            ans.push_back(temp);
        }
        return ans;
    }
};