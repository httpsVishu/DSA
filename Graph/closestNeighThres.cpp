class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int thres) {
        //make distance matrix
        vector<vector<int>> dist(n, vector<int> (n, 1e9));
        for (auto it: edges){
            //since bidirectional
            dist[it[0]][it[1]] = it[2];
            dist[it[1]][it[0]] = it[2];
        }
        //make self distance as 0
        for (int i = 0; i < n; i++) dist[i][i] = 0;
        //intial dist array made

        //now run wsa
        for (int k = 0; k < n; k++){
            for (int i = 0; i < n; i++){
                for (int j= 0; j < n; j++){
                    //agar koi vai ureachable h, agli iterationme chlo
                    if (dist[i][k] == 1e9 || dist[k][j] == 1e9) continue;
                    //varna update dist
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
        //we got our final dist matrix
        int cntMax = n; //max koi node sbhi node tk reachable hoga, we need smallest
        int cityNo = -1; //tells our node
        //go through all nodes
        for (int i = 0; i < n; i++){
            int cnt = 0; //stores count jin nodes se dist thres se kam h
            for (int j = 0; j < n; j++){
                if (dist[i][j] <= thres){
                    cnt++;
                }
            }
            //agr ye cntMax se km h to its our preferabbble
            if (cnt <= cntMax){
                cntMax = cnt;
                cityNo = i;
            }
        }
        return cityNo;
    }
};

//phle sbhi nodes ka sbhi nodes s edistnace nikalo using wsa (can use DA for each node)
//fir hr city ko dokho kitno se reachable h, jo km h vo ans
//if tie, choose the maximum value one