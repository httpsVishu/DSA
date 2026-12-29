class Solution {
public:
    int jump(vector<int>& nums) {
        //ranges me khelo, lowest kha tk ja skte h, farthest kha tk
        int n = nums.size();
        if (n <= 1) return 0;
        int jumps = 0;
        //since ranges take l and r
        int l = 0;
        int r = 0;
        //jb tk r cant exceed n-1 
        while (r < n-1){
            //farthest point dekho, current range me jitne bhi el h, sbka farthets dekho, jo sbse bda hoga vo aage jake r bnega
            int farthest = -1e9;
            for (int i = l; i <= r; i++){
                farthest = max(farthest, i + nums[i]);
            }
            //agar range se bahar hi ni nikal paye to
            if (farthest <= r) return -1;

            jumps++;
            l = r+1; //sbse closest range is just next place of current range
            r = farthest;
        }
        return jumps;
    }
};

//if (farthest <= r) return -1;
//ques me already guranteed h end milega, in case end na mile to -1
//e.g. [4,0,0,0,0,0,2]
//isme 4   0,0,0,0   
//ye first range bnegi, farthest hmesha isi range me fasa rhega
