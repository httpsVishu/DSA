class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        queue<pair<int, pair<int, int>>> q;
        int n = grid.size();
        int m = grid[0].size();
        //edge cases
        if (grid[0][0] == 1 || grid[n-1][m-1] == 1) return -1;
        if (n == 1 && m == 1) return 1;
        vector<vector<int>> dist(n, vector<int> (m, 1e9));
        //mark src in dist
        dist[0][0] = 1;
        //push in q
        q.push({1, {0, 0}});
        //for movement
        int dr[] = {-1, -1, 0, +1, +1, +1, 0, -1};
        int dc[] = {0, +1, +1, +1, 0, -1, -1, -1};
        while (!q.empty()){
            auto it = q.front();
            int dis = it.first;
            int row = it.second.first;
            int col = it.second.second;
            q.pop();
            //iterate in movements
            for (int i = 0; i < 8; i++){
                int nrow = row + dr[i];
                int ncol = col + dc[i];
                //check validity + should be 0  + dis + 1 should be less vha tk ka original se
                if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && grid[nrow][ncol] == 0 && (dis + 1 < dist[nrow][ncol])){
                    //update dist
                    dist[nrow][ncol] = dis + 1;
                    //before pushing, check have we reached the dest?
                    if (nrow == n-1 && ncol == n-1) return (dis + 1);
                    //push
                    q.push({dis + 1, {nrow, ncol}});
                }
            }
        }
        return -1;
    }
};

//since its a binary maze, we can use a queue instead of a pq
//given source is {0,0} and dest is {n-1, n-1}
//grid is n*n
//ques says "The length of a clear path is the number of visited cells of this path." therefore dist[o][o] = 1 not 0, hence queue me bhi {1, {0, 0}}

//edge cases, agar 1*1 h to start == end rteurn 1 straight
//agr start ya end 1  to bfs kabhi  hoga hi nhi return -1