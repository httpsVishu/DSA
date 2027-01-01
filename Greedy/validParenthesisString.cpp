class Solution {
public:
    bool checkValidString(string s) {
        int n = s.length();
        int cnt = 0;
        //pass 1
        for (int i = 0; i < n; i++){
            if (s[i] == '(' || s[i] == '*'){
                cnt++;
            } else{
                cnt--;
            }
            //agar negative ho gya to return false
            if (cnt < 0) return false;
        }
        //reinitialise to 0
        cnt = 0;
        //pass 2
        for (int i = n-1; i >= 0; i--){
            if (s[i] == ')' || s[i] == '*'){
                cnt++;
            } else{
                cnt--;
            }
            //agar negative ho gya to return false
            if (cnt < 0) return false;
        }
        return true;
    }
};

//do 2 passes: l-R and r-L
//first pass me consider star as opening bracket, do cnt++ if true else --
//agle me consider star as closing bracket, do cnt++ if true else --
//cnt has to be positive or 0 also works
//cnt kisi bhi point negative hua to false
//it auotmatciallly handles blank case