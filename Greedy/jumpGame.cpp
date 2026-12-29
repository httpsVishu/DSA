class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        //ye dekho hm kaha tk ja skte h, agar last index tk phoch hi ni pa rhe to vhi khtm
        int maxInd = 0;
        //sbhi elements pe chlo
        for (int i = 0; i < n; i++){
            //agr ye maxInd se bda h, measn kaise bhi krke hm yha tk aa hi nhi skte, not possible
            if (i > maxInd) return false;
            //is index pe jispe hm aaye h, yha se max kha tk ja skte h
            maxInd = max(maxInd, i + nums[i]); //i means jha hm h + nums[i] jha tk hm ja skte h
        }
        //ye for loop complete ho jati h means we can reach
        return true;
    }
};