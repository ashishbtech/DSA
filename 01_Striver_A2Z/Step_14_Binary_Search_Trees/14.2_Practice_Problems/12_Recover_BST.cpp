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
    void collectInorder(TreeNode *root, vector<int> &vals)
    {
        if (root == nullptr)
            return;
        collectInorder(root->left, vals);
        vals.push_back(root->val);
        collectInorder(root->right, vals);
    }

    void overwriteInorder(TreeNode *root, vector<int> &vals, int &idx)
    {
        if (root == nullptr)
            return;
        overwriteInorder(root->left, vals, idx);
        root->val = vals[idx++];
        overwriteInorder(root->right, vals, idx);
    }

    void checkViolation(TreeNode *curr, TreeNode *&prev,
                        TreeNode *&first, TreeNode *&middle, TreeNode *&last)
    {
        if (prev != nullptr && prev->val > curr->val)
        {
            if (first == nullptr)
            {
                first = prev;
                middle = curr;
            }
            else
            {
                last = curr;
            }
        }
        prev = curr;
    }

    void inorderBetter(TreeNode *root, TreeNode *&prev,
                       TreeNode *&first, TreeNode *&middle, TreeNode *&last)
    {
        if (root == nullptr)
            return;

        inorderBetter(root->left, prev, first, middle, last);
        checkViolation(root, prev, first, middle, last);
        inorderBetter(root->right, prev, first, middle, last);
    }

public:
    // APPROACH 1: Brute Force (Inorder + Sort + Overwrite)
    // Time Complexity: O(N log N) | Space Complexity: O(N)
    void recoverTreeBrute(TreeNode *root)
    {
        vector<int> vals;
        collectInorder(root, vals);
        sort(vals.begin(), vals.end());

        int idx = 0;
        overwriteInorder(root, vals, idx);
    }

    // APPROACH 2: Better (Single Inorder DFS with 4 Pointers)
    // Time Complexity: O(N) | Space Complexity: O(H) stack space
    void recoverTreeBetter(TreeNode *root)
    {
        TreeNode *prev = nullptr, *first = nullptr, *middle = nullptr, *last = nullptr;

        inorderBetter(root, prev, first, middle, last);

        if (first != nullptr && last != nullptr)
        {
            swap(first->val, last->val);
        }
        else if (first != nullptr && middle != nullptr)
        {
            swap(first->val, middle->val);
        }
    }

    // APPROACH 3: Optimal (Morris Inorder Traversal — True O(1) Space)
    // Time Complexity: O(N) amortized | Space Complexity: O(1) auxiliary
    void recoverTree(TreeNode *root)
    {
        TreeNode *prev = nullptr, *first = nullptr, *middle = nullptr, *last = nullptr;
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            if (curr->left == nullptr)
            {
                checkViolation(curr, prev, first, middle, last);
                curr = curr->right;
            }
            else
            {
                TreeNode *pred = curr->left;
                while (pred->right != nullptr && pred->right != curr)
                {
                    pred = pred->right;
                }

                if (pred->right == nullptr)
                {
                    pred->right = curr;
                    curr = curr->left;
                }
                else
                {
                    pred->right = nullptr;
                    checkViolation(curr, prev, first, middle, last);
                    curr = curr->right;
                }
            }
        }

        if (first != nullptr && last != nullptr)
        {
            swap(first->val, last->val);
        }
        else if (first != nullptr && middle != nullptr)
        {
            swap(first->val, middle->val);
        }
    }
};

void printInorder(TreeNode *root)
{
    if (root == nullptr)
        return;
    printInorder(root->left);
    cout << root->val << " ";
    printInorder(root->right);
}

int main()
{
    Solution obj;

    // Case 1: Non-adjacent nodes swapped (3 and 1)
    //         3
    //        / \
    //       1   4
    //          /
    //         2
    TreeNode *root1 = new TreeNode(3);
    root1->left = new TreeNode(1);
    root1->right = new TreeNode(4);
    root1->right->left = new TreeNode(2);

    cout << "Case 1 Before: ";
    printInorder(root1);
    cout << "\n";
    // Expected: 1 3 2 4

    obj.recoverTree(root1);

    cout << "Case 1 After:  ";
    printInorder(root1);
    cout << "\n\n";
    // Expected: 1 2 3 4

    // Case 2: Adjacent nodes swapped (1 and 3)
    //         1
    //        /
    //       3
    //        \
    //         2
    TreeNode *root2 = new TreeNode(1);
    root2->left = new TreeNode(3);
    root2->left->right = new TreeNode(2);

    cout << "Case 2 Before: ";
    printInorder(root2);
    cout << "\n";
    // Expected: 3 2 1

    obj.recoverTree(root2);

    cout << "Case 2 After:  ";
    printInorder(root2);
    cout << "\n";
    // Expected: 1 2 3

    return 0;
}