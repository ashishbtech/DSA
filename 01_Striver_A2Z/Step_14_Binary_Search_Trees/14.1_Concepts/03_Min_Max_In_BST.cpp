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
public:
    // BETTER APPROACH: Recursive Min and Max
    // Time Complexity: O(H) | Space Complexity: O(H) stack space
    int findMinRecursive(TreeNode *root)
    {
        if (root == nullptr)
            return -1;
        if (root->left == nullptr)
            return root->val;
        return findMinRecursive(root->left);
    }

    int findMaxRecursive(TreeNode *root)
    {
        if (root == nullptr)
            return -1;
        if (root->right == nullptr)
            return root->val;
        return findMaxRecursive(root->right);
    }

    // OPTIMAL APPROACH: Iterative Min and Max
    // Time Complexity: O(H) | Space Complexity: O(1)
    int findMin(TreeNode *root)
    {
        if (root == nullptr)
            return -1;

        TreeNode *curr = root;
        while (curr->left != nullptr)
        {
            curr = curr->left;
        }
        return curr->val;
    }

    int findMax(TreeNode *root)
    {
        if (root == nullptr)
            return -1;

        TreeNode *curr = root;
        while (curr->right != nullptr)
        {
            curr = curr->right;
        }
        return curr->val;
    }
};

int main()
{
    Solution obj;

    // Constructing the BST:
    //          8
    //        /   \
    //       5     12
    //      / \   /  \
    //     4   7 10   14
    //        /      /
    //       6      13
    TreeNode *root = new TreeNode(8);
    root->left = new TreeNode(5);
    root->right = new TreeNode(12);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(7);
    root->left->right->left = new TreeNode(6);
    root->right->left = new TreeNode(10);
    root->right->right = new TreeNode(14);
    root->right->right->left = new TreeNode(13);

    cout << "Minimum value in BST (Optimal): " << obj.findMin(root) << "\n";
    // Expected: 4

    cout << "Maximum value in BST (Optimal): " << obj.findMax(root) << "\n";
    // Expected: 14

    return 0;
}