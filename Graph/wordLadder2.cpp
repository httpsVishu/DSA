//optimised approach, not preferred for inws

class Solution {
    unordered_map<string, int> mpp;
    vector<vector<string>> ans;
    string b;

private:
    void dfs(string word, vector<string>& seq){
        //base case, agar word bw ho jaye to add in ans and return
        if (word == b){
            //reverse krlo as we need from start to end
            reverse(seq.begin(), seq.end());
            //add in ans
            ans.push_back(seq);
            //return krne se phle reverse the seq back kyuki baki algo works on end -> begin sequence
            reverse(seq.begin(), seq.end());
            return;
        }

        //store initial steps
        int steps = mpp[word];
        //traverse and change char in word and match
        for (int i = 0; i < word.size(); i++){
            int original = word[i];
            for (char ch = 'a'; ch <= 'z'; ch++){
                word[i] = ch;
                //word mpp me ho and ye naya word 1 step piche hona chiaye hence isme 1 add krne pe current steps aaye
                if ((mpp.find(word) != mpp.end()) && (mpp[word] + 1 == steps)){
                    //means its part of our shortes path
                    seq.push_back(word);
                    //is word pe dfs call kro
                    dfs(word, seq);
                    //remove from seq taki next wale work on correct ones
                    seq.pop_back();
                }
                //make word phhle jaisa
                word[i] = original;
            }
        }
    }

public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        unordered_set<string> st(wordList.begin(), wordList.end());
        queue<string> q;
        //push beginword in this
        q.push(beginWord);
        //mark in map
        mpp[beginWord] = 1;
        //set global variable b as bw, taki easily access kr paye
        b = beginWord;
        //calculate size of beginWord, as her word ka size same, ek bar calc krlo, bar bar code ni krega calc
        int size = beginWord.size();
        //erase from set
        st.erase(beginWord);
        
        while (!q.empty()){
            //access the word and steps kitne pe h
            string word = q.front();
            int steps = mpp[word];
            q.pop();

            //in future, agar word ew ho jaye, to stop as min path yhi tk ka hoga
            if (word == endWord) break;

            //traverse in word and change all characters
            for (int i = 0; i < size; i++){
                //store original char taki phle jaisa bana ske aage wale ke liye
                char original = word[i];
                for (char ch = 'a'; ch <= 'z'; ch++){
                    word[i] = ch;
                    //check if in set
                    if (st.count(word) > 0){
                        //means set me h to push in queue, amrk in mpp and erase from set
                        q.push(word);
                        mpp[word] = steps + 1;
                        st.erase(word);
                    }
                }
                //make word phle jaisa for next char
                word[i] = original;
            }
        }

        //all steps stored in mpp, now need to backtract, last to start
        if (mpp.find(endWord) != mpp.end()){
            vector<string> seq;
            seq.push_back(endWord);
            dfs(endWord, seq);
        }

        return ans;
    }
};