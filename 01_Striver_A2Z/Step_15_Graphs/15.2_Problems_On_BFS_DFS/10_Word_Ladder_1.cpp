#include <bits/stdc++.h>
using namespace std;

class Solution
{
private:
    bool differsByOne(const string &a, const string &b)
    {
        int diff = 0;
        for (int i = 0; i < (int)a.size(); i++)
        {
            if (a[i] != b[i])
            {
                diff++;
                if (diff > 1)
                    return false;
            }
        }
        return diff == 1;
    }

public:
    // APPROACH 1: Brute Force (BFS Scanning All Unvisited Words in wordList)
    // Time Complexity: O(N^2 * L) | Space Complexity: O(N * L)
    int wordLadderLengthBrute(string startWord, string targetWord,
                              const vector<string> &wordList)
    {
        int n = wordList.size();
        vector<int> vis(n, 0);
        queue<pair<string, int>> q;
        q.push({startWord, 1});

        while (!q.empty())
        {
            auto [word, steps] = q.front();
            q.pop();

            if (word == targetWord)
                return steps;

            for (int i = 0; i < n; i++)
            {
                if (!vis[i] && differsByOne(word, wordList[i]))
                {
                    vis[i] = 1;
                    q.push({wordList[i], steps + 1});
                }
            }
        }

        return 0;
    }

    // APPROACH 2: Optimal (BFS + unordered_set Character Substitution — Striver's Standard)
    // Time Complexity: O(N * L * 26 * L) avg | Space Complexity: O(N * L)
    int wordLadderLength(string startWord, string targetWord,
                         const vector<string> &wordList)
    {
        unordered_set<string> st(wordList.begin(), wordList.end());
        if (st.find(targetWord) == st.end())
            return 0;

        queue<pair<string, int>> q;
        q.push({startWord, 1});
        st.erase(startWord);

        while (!q.empty())
        {
            string word = q.front().first;
            int steps = q.front().second;
            q.pop();

            if (word == targetWord)
                return steps;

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
                        // Erase immediately on discovery to prevent revisiting
                        st.erase(word);
                        q.push({word, steps + 1});
                    }
                }
                word[i] = original;
            }
        }

        return 0;
    }

    // APPROACH 3: Interview Follow-Up (Bidirectional BFS)
    // Time Complexity: O(N * L^2) worst case (much faster in practice) | Space Complexity: O(N * L)
    int wordLadderLengthBidirectional(string startWord, string targetWord,
                                      const vector<string> &wordList)
    {
        unordered_set<string> dict(wordList.begin(), wordList.end());
        if (dict.find(targetWord) == dict.end())
            return 0;

        unordered_set<string> beginSet = {startWord};
        unordered_set<string> endSet = {targetWord};
        dict.erase(startWord);
        dict.erase(targetWord);

        int steps = 1;

        while (!beginSet.empty() && !endSet.empty())
        {
            // Always expand the smaller frontier
            if (beginSet.size() > endSet.size())
            {
                swap(beginSet, endSet);
            }

            unordered_set<string> nextLevel;

            for (string word : beginSet)
            {
                for (int i = 0; i < (int)word.size(); i++)
                {
                    char original = word[i];
                    for (char ch = 'a'; ch <= 'z'; ch++)
                    {
                        if (ch == original)
                            continue;
                        word[i] = ch;

                        if (endSet.find(word) != endSet.end())
                        {
                            return steps + 1;
                        }

                        if (dict.find(word) != dict.end())
                        {
                            dict.erase(word);
                            nextLevel.insert(word);
                        }
                    }
                    word[i] = original;
                }
            }

            beginSet = move(nextLevel);
            steps++;
        }

        return 0;
    }
};

int main()
{
    Solution obj;

    vector<string> wordList1 = {"hot", "dot", "dog", "lot", "log", "cog"};
    cout << "Example 1 (Brute):         " << obj.wordLadderLengthBrute("hit", "cog", wordList1) << "\n";
    cout << "Example 1 (Optimal BFS):   " << obj.wordLadderLength("hit", "cog", wordList1) << "\n";
    cout << "Example 1 (Bidirectional): " << obj.wordLadderLengthBidirectional("hit", "cog", wordList1) << "\n";

    vector<string> wordList2 = {"des", "der", "dfr", "dgt", "dfs"};
    cout << "\nExample 2 (Optimal BFS):   " << obj.wordLadderLength("der", "dfs", wordList2) << "\n";

    vector<string> wordList3 = {"hot", "dot", "dog", "lot", "log"};
    cout << "Example 3 (Unreachable):   " << obj.wordLadderLength("hit", "cog", wordList3) << "\n";

    return 0;
}