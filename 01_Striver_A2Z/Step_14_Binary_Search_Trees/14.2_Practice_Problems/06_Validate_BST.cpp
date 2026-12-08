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

    bool validateRange(TreeNode *root, long long minVal, long long maxVal)
    {
        if (root == nullptr)
            return true;

        if (root->val <= minVal || root->val >= maxVal)
        {
            return false;
        }

        return validateRange(root->left, minVal, root->val) &&
               validateRange(root->right, root->val, maxVal);
    }

public:
    // APPROACH 1: Brute Force (Inorder Traversal Array)
    // Time Complexity: O(N) | Space Complexity: O(N)
    bool isValidBSTBrute(TreeNode *root)
    {
        vector<int> inorder;
        storeInorder(root, inorder);

        for (int i = 1; i < inorder.size(); i++)
        {
            if (inorder[i] <= inorder[i - 1])
            {
                return false;
            }
        }
        return true;
    }

    // APPROACH 2: Optimal (Top-Down Range Validation)
    // Time Complexity: O(N) | Space Complexity: O(H) stack space
    bool isValidBST(TreeNode *root)
    {
        return validateRange(root, LLONG_MIN, LLONG_MAX);
    }
};

int main()
{
    Solution obj;

    // Tree 1: Valid BST
    //          10
    //         /  \
    //        5    15
    //            /  \
    //           12  20
    TreeNode *validRoot = new TreeNode(10);
    validRoot->left = new TreeNode(5);
    validRoot->right = new TreeNode(15);
    validRoot->right->left = new TreeNode(12);
    validRoot->right->right = new TreeNode(20);

    // Tree 2: Invalid BST (Classic Trap: 8 < 15 locally, but 8 < 10 globally)
    //          10
    //         /  \
    //        5    15
    //            /  \
    //           8   20
    TreeNode *invalidRoot = new TreeNode(10);
    invalidRoot->left = new TreeNode(5);
    invalidRoot->right = new TreeNode(15);
    invalidRoot->right->left = new TreeNode(8);
    invalidRoot->right->right = new TreeNode(20);

    TreeNode *edgeRoot = new TreeNode(INT_MAX);

    cout << "Tree 1 (Valid BST):   " << (obj.isValidBST(validRoot) ? "True" : "False") << "\n";
    // Expected: True

    cout << "Tree 2 (Trap Tree):   " << (obj.isValidBST(invalidRoot) ? "True" : "False") << "\n";
    // Expected: False

    cout << "Tree 3 (INT_MAX):     " << (obj.isValidBST(edgeRoot) ? "True" : "False") << "\n";
    // Expected: True

    return 0;
}