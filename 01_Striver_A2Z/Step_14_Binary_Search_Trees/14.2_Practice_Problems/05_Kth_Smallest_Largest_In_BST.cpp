#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution
{
private:
    void storeInorder(TreeNode *root, vector<int> &inorder)
    {
        if (root == nullptr)
            return;
        storeInorder(root->left, inorder);
        inorder.push_back(root->val);
        storeInorder(root->right, inorder);
    }

    void inorderCounter(TreeNode *root, int k, int &cnt, int &ans)
    {
        if (root == nullptr || cnt >= k)
            return;

        inorderCounter(root->left, k, cnt, ans);
        cnt++;
        if (cnt == k)
        {
            ans = root->val;
            return;
        }
        inorderCounter(root->right, k, cnt, ans);
    }

    void reverseInorderCounter(TreeNode *root, int k, int &cnt, int &ans)
    {
        if (root == nullptr || cnt >= k)
            return;

        reverseInorderCounter(root->right, k, cnt, ans);
        cnt++;
        if (cnt == k)
        {
            ans = root->val;
            return;
        }
        reverseInorderCounter(root->left, k, cnt, ans);
    }

public:
    // APPROACH 1: Brute Force (Full Inorder Array)
    // Time Complexity: O(N) | Space Complexity: O(N)
    pair<int, int> kthSmallestAndLargestBrute(TreeNode *root, int k)
    {
        vector<int> inorder;
        storeInorder(root, inorder);

        int n = inorder.size();
        if (k < 1 || k > n)
            return {-1, -1};

        return {inorder[k - 1], inorder[n - k]};
    }

    // APPROACH 2: Better (Recursive Inorder / Reverse Inorder with Counter)
    // Time Complexity: O(H + k) | Space Complexity: O(H) stack space
    int kthSmallestBetter(TreeNode *root, int k)
    {
        int cnt = 0, ans = -1;
        inorderCounter(root, k, cnt, ans);
        return ans;
    }

    int kthLargestBetter(TreeNode *root, int k)
    {
        int cnt = 0, ans = -1;
        reverseInorderCounter(root, k, cnt, ans);
        return ans;
    }

    // APPROACH 3: Optimal (Morris Inorder Traversal — O(1) Space)
    // Time Complexity: O(N) amortized | Space Complexity: O(1) auxiliary
    int kthSmallest(TreeNode *root, int k)
    {
        int cnt = 0, ans = -1;
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            if (curr->left == nullptr)
            {
                cnt++;
                if (cnt == k)
                    ans = curr->val;
                curr = curr->right;
            }
            else
            {
                TreeNode *prev = curr->left;
                while (prev->right != nullptr && prev->right != curr)
                {
                    prev = prev->right;
                }

                if (prev->right == nullptr)
                {
                    prev->right = curr;
                    curr = curr->left;
                }
                else
                {
                    prev->right = nullptr;
                    cnt++;
                    if (cnt == k)
                        ans = curr->val;
                    curr = curr->right;
                }
            }
        }

        return ans;
    }

    // APPROACH 3: Optimal (Reverse Morris Inorder Traversal — O(1) Space)
    // Time Complexity: O(N) amortized | Space Complexity: O(1) auxiliary
    int kthLargest(TreeNode *root, int k)
    {
        int cnt = 0, ans = -1;
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            if (curr->right == nullptr)
            {
                cnt++;
                if (cnt == k)
                    ans = curr->val;
                curr = curr->left;
            }
            else
            {
                TreeNode *prev = curr->right;
                while (prev->left != nullptr && prev->left != curr)
                {
                    prev = prev->left;
                }

                if (prev->left == nullptr)
                {
                    prev->left = curr;
                    curr = curr->right;
                }
                else
                {
                    prev->left = nullptr;
                    cnt++;
                    if (cnt == k)
                        ans = curr->val;
                    curr = curr->left;
                }
            }
        }

        return ans;
    }
};

int main()
{
    Solution obj;

    // Constructing the BST:
    //          5
    //        /   \
    //       3     7
    //      / \   / \
    //     2   4 6   8
    //    /
    //   1
    TreeNode *root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(7);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    root->left->left->left = new TreeNode(1);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(8);

    int k = 3;

    auto bruteAns = obj.kthSmallestAndLargestBrute(root, k);
    cout << "Brute   -> " << k << "-th Smallest: " << bruteAns.first
         << " | " << k << "-th Largest: " << bruteAns.second << "\n";

    cout << "Better  -> " << k << "-th Smallest: " << obj.kthSmallestBetter(root, k)
         << " | " << k << "-th Largest: " << obj.kthLargestBetter(root, k) << "\n";

    cout << "Optimal -> " << k << "-th Smallest: " << obj.kthSmallest(root, k)
         << " | " << k << "-th Largest: " << obj.kthLargest(root, k) << "\n";
    // Expected: 3-th Smallest: 3 | 3-th Largest: 6

    return 0;
}