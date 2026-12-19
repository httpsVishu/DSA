class Solution {
  public:
    int minSteps(vector<int>& arr, int start, int end) {
        //queue lo
        queue<pair<int, int>> q;
        q.push({start, 0});
        //dist array lo
        vector<int> dist(1000, 1e9);
        dist[start] = 0;
        int mod = 1000;
        if (start == end) return 0;
        while (!q.empty()){
            //access the front
            int node = q.front().first;
            int steps = q.front().second;
            q.pop();
            //iterate over array given to find new nodes
            for (auto it: arr){
                int num = (it * node) % mod;
                //agar steps + 1 chota h means hm num tk km step me phoch skte h
                if (steps + 1 < dist[num]){
                    //update
                    dist[num] = steps + 1;
                    //agr num end ho to return krdo tbhi no need to push any futher
                    if (end == num) return steps + 1;
                    q.push({num, steps + 1});
                }
            }
        }
        return -1;
    }
};

//Fun Fact: this ques was set by Striver when he was an intern at GFG in 2019