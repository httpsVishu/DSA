class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>,
                       greater<pair<int, pair<int, int>>>> pq;
        int n = heights.size();
        int m = heights[0].size();

        //dist matrix to store effort
        vector<vector<int>> dist(n, vector<int> (m, 1e9));
        //src is (0,0), dst is (n-1, m-1)
        //effort at src is 0
        dist[0][0] = 0;
        //pq me push krdo starting location and effort format: (effort, (row, col))
        pq.push({0,{0, 0}});
        //need to move in 4 direction
        int dr[] = {-1, 0, +1, 0};
        int dc[] = {0, +1, 0, -1};

        while (!pq.empty()){
            //access the top
            auto it = pq.top();
            pq.pop();
            int diff = it.first;
            int row = it.second.first;
            int col = it.second.second;

            //agar ye row and col in future dst ke ho gye to stop krke return krdo
            if (row == n-1 && col == m-1) return diff; 

            //varna aage chalo
            //iterate in 4 dirxn
            for (int i = 0; i < 4; i++){
                int nrow = row + dr[i];
                int ncol = col + dc[i];
                //check validity
                if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m){
                    //calculate effort vha tk jane ka, ya to purane wala jyada hua to vo varna naya wala jo calc hua h vo
                    int newEffort = max(abs(heights[nrow][ncol] - heights[row][col]), diff);
                    //agar ye agar km hua nrow ncol tk jane ke purane effort se
                    if (newEffort < dist[nrow][ncol]){
                        dist[nrow][ncol] = newEffort;
                        pq.push({newEffort, {nrow, ncol}});
                    }
                }
            }
        }
        return 0; //unreachable
    }
};