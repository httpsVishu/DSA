class Solution {
public:
    static bool comp(vector<int>& a, vector<int>& b){
        return a[1] < b[1];
    }
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        int n = intervals.size();
        //sort as per end time
        sort(intervals.begin(), intervals.end(), comp);
        //first intervals always executed
        int cnt = 1;
        int endTime = intervals[0][1];
        //iterate on rest
        for (int i = 1; i < n; i++){
            //agar new inetrval ka start >= ho tbhi update
            if (intervals[i][0] >= endTime){
                cnt++;
                endTime = intervals[i][1];
            }
        }
        return (n - cnt);
    }
};

//total intervals me se non overlapping wale  nikal do, bache jitne vo overlapping
//is ques me >= allowed h