class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        //sort krdo dono ko
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());
        //take pointers and start traverse
        int l = 0;
        int r = 0;
        int n = g.size();
        int m = s.size();
        //jb tk cookies and bache khtm na ho jaye
        while (l < m && r < n){
            //agr cookie is greater than equal to greed factor, means can be assigned
            if (s[l] >= g[r]){
                //assigned, now go to next child
                r++;
            }
            l++; //always go to next cookie
        }
        return r;
    }
};