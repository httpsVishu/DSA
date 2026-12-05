class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        //need queue for bfs
        queue<pair<string, int>> q;
        //need to insert the beginWord in it
        q.push({beginWord, 1});

        //need a set taki jo jo el q me jata jaye, use nikalte jaye so that we dont go through seen elements
        unordered_set<string> st(wordList.begin(), wordList.end());
        //as beginWOrd already pushed in q, we can erase it from st
        st.erase(beginWord);

        while (!q.empty()){
            //access the word and steps
            string word = q.front().first;
            int steps = q.front().second;
            //pop it
            q.pop();

            //in case future me koi word q me aya and vo endWord hua, we can stop vhi pe
            if (word == endWord) return steps;

            //nhi to replace every char fro a-z
            for (int i = 0; i < word.size(); i++){
                //store original ith char, taki end me phle jaise bana ske to make right combination for next chars
                char original = word[i];
                //check with all char
                for (char ch = 'a'; ch <= 'z'; ch++){
                    word[i] = ch;
                    //check if present in set
                    if (st.find(word) != st.end()){
                        //push in q and erase from set
                        q.push({word, steps + 1});
                        st.erase(word);
                    }
                }
                //make the word original so that i+1 char ke liye shi word ho
                word[i] = original;
            }
        }
        return 0;
    }
};

//we will use bfs as hm hr level pe char change kr rhe honge