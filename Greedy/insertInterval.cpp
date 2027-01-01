class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {
        int n = intervals.size();
        //need to store ans
        vector<vector<int>> ans;
        int i = 0;

        //first section
        while (i < n && intervals[i][1] < newInterval[0]){
            //non overlapping, hence add
            ans.push_back(intervals[i]);
            i++;
        }

        //2nd section, now we are sure end !< start of newInterval
        while (i < n && intervals[i][0] <= newInterval[1]){
            newInterval[0] = min(intervals[i][0], newInterval[0]);
            newInterval[1] = max(intervals[i][1], newInterval[1]);
            i++;
        }
        ans.push_back(newInterval);

        //3rd section
        while (i < n){
            ans.push_back(intervals[i]);
            i++;
        }

        return ans;
    }
};

// we can break the problem in 3 sections: first which do not overalps, middle tht overlaps and third that do not overlaps
//(1,2), (3,4), (6, 8), (11,13)   ----- (5,7)
//first section ke liye end of interval < start of newIn

//middle section: means first section ki conditon false, it should also satisfy
//interval ka start should be <= end of newIn (6 < 7)
//new Interval = (min of all overlapping, max of all overlapping)

//jo bach gye vo 3rd section (non overlapping)