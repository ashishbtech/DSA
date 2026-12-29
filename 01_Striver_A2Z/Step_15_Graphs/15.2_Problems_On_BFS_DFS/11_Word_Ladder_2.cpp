#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    void dfsBacktrack(string word, const string &startWord,
                      unordered_map<string, int> &distMap,
                      vector<string> &seq, vector<vector<string>> &ans)
    {
        if (word == startWord)
        {
            reverse(seq.begin(), seq.end());
            ans.push_back(seq);
            reverse(seq.begin(), seq.end());
            return;
        }

        int steps = distMap[word];
        int wordLen = word.size();

        for (int i = 0; i < wordLen; i++)
        {
            char original = word[i];
            for (char ch = 'a'; ch <= 'z'; ch++)
            {
                if (ch == original)
                    continue;
                word[i] = ch;

                if (distMap.find(word) != distMap.end() && distMap[word] + 1 == steps)
                {
                    seq.push_back(word);
                    dfsBacktrack(word, startWord, distMap, seq, ans);
                    seq.pop_back();
                }
            }
            word[i] = original;
        }
    }

public:
    // APPROACH 1: Level-by-Level Path BFS (Striver G-30 — Interview & GfG Standard)
    // Passes GfG / standard interviews; can TLE/MLE on strict LeetCode 126 test cases
    vector<vector<string>> findSequencesBFS(string startWord, string targetWord,
                                            const vector<string> &wordList)
    {
        unordered_set<string> st(wordList.begin(), wordList.end());
        vector<vector<string>> ans;
        if (st.find(targetWord) == st.end())
            return ans;

        queue<vector<string>> q;
        q.push({startWord});

        vector<string> usedOnLevel;
        usedOnLevel.push_back(startWord);
        int level = 0;

        while (!q.empty())
        {
            vector<string> vec = q.front();
            q.pop();

            if (!ans.empty() && vec.size() > ans[0].size())
                break;

            if ((int)vec.size() > level)
            {
                level++;
                for (const string &w : usedOnLevel)
                {
                    st.erase(w);
                }
                usedOnLevel.clear();
            }

            string word = vec.back();

            if (word == targetWord)
            {
                if (ans.empty() || ans[0].size() == vec.size())
                {
                    ans.push_back(vec);
                }
                continue;
            }

            for (int i = 0; i < (int)word.size(); i++)
            {
                char original = word[i];
                for (char ch = 'a'; ch <= 'z'; ch++)
                {
                    if (ch == original)
                        continue;
                    word[i] = ch;

                    if (st.find(word) != st.end())
                    {
                        vec.push_back(word);
                        q.push(vec);
                        usedOnLevel.push_back(word);
                        vec.pop_back();
                    }
                }
                word[i] = original;
            }
        }

        return ans;
    }

    // APPROACH 2: Optimal BFS Distance Map + Reverse DFS Backtracking (Striver G-31 / LeetCode 126)
    // Time Complexity: O(N * L^2 * 26) BFS + Reverse DFS over shortest paths only
    vector<vector<string>> findSequences(string startWord, string targetWord,
                                         const vector<string> &wordList)
    {
        unordered_set<string> st(wordList.begin(), wordList.end());
        vector<vector<string>> ans;
        if (st.find(targetWord) == st.end())
            return ans;

        unordered_map<string, int> distMap;
        queue<string> q;

        q.push(startWord);
        distMap[startWord] = 1;
        st.erase(startWord);

        int wordLen = startWord.size();

        while (!q.empty())
        {
            string word = q.front();
            int steps = distMap[word];
            q.pop();

            if (word == targetWord)
                break;

            for (int i = 0; i < wordLen; i++)
            {
                char original = word[i];
                for (char ch = 'a'; ch <= 'z'; ch++)
                {
                    if (ch == original)
                        continue;
                    word[i] = ch;

                    if (st.find(word) != st.end())
                    {
                        q.push(word);
                        st.erase(word);
                        distMap[word] = steps + 1;
                    }
                }
                word[i] = original;
            }
        }

        if (distMap.find(targetWord) != distMap.end())
        {
            vector<string> seq = {targetWord};
            dfsBacktrack(targetWord, startWord, distMap, seq, ans);
        }

        return ans;
    }
};

void printSequences(const vector<vector<string>> &sequences)
{
    if (sequences.empty())
    {
        cout << "[]\n";
        return;
    }
    for (const auto &seq : sequences)
    {
        for (int i = 0; i < (int)seq.size(); i++)
        {
            cout << seq[i] << (i + 1 < (int)seq.size() ? " -> " : "");
        }
        cout << "\n";
    }
}

int main()
{
    Solution obj;

    vector<string> wordList1 = {"hot", "dot", "dog", "lot", "log", "cog"};
    cout << "Example 1 (Approach 1 — Path BFS):\n";
    printSequences(obj.findSequencesBFS("hit", "cog", wordList1));
    cout << "\nExample 1 (Approach 2 — Optimal BFS + Reverse DFS):\n";
    printSequences(obj.findSequences("hit", "cog", wordList1));

    vector<string> wordList2 = {"pat", "bot", "pot", "poz", "coz"};
    cout << "\nExample 2 (Optimal):\n";
    printSequences(obj.findSequences("bat", "coz", wordList2));

    vector<string> wordList3 = {"hot", "dot", "dog", "lot", "log"};
    cout << "\nExample 3 (Unreachable):\n";
    printSequences(obj.findSequences("hit", "cog", wordList3));

    return 0;
}