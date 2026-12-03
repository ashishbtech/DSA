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
    void inorderHelper(TreeNode *root, int key, int &ceilVal)
    {
        if (root == nullptr || ceilVal != -1)
            return;

        inorderHelper(root->left, key, ceilVal);
        if (ceilVal == -1 && root->val >= key)
        {
            ceilVal = root->val;
            return;
        }
        inorderHelper(root->right, key, ceilVal);
    }

public:
    // APPROACH 1: Brute Force (Inorder Traversal)
    // Time Complexity: O(N) | Space Complexity: O(H)
    int findCeilBrute(TreeNode *root, int key)
    {
        int ceilVal = -1;
        inorderHelper(root, key, ceilVal);
        return ceilVal;
    }

    // APPROACH 2: Optimal Iterative BST Walk
    // Time Complexity: O(H) | Space Complexity: O(1)
    int findCeil(TreeNode *root, int key)
    {
        int ceilVal = -1;

        while (root != nullptr)
        {
            if (root->val == key)
            {
                ceilVal = root->val;
                return ceilVal;
            }

            if (key > root->val)
            {
                // Current node is too small; look for larger values on the right
                root = root->right;
            }
            else
            {
                // Current node is a valid candidate; record it and try to tighten on the left
                ceilVal = root->val;
                root = root->left;
            }
        }

        return ceilVal;
    }
};

int main()
{
    Solution obj;

    // Constructing the BST:
    //          10
    //         /  \
    //        5    13
    //       / \   / \
    //      3   6 11  14
    //     / \   \
    //    2   4   9
    TreeNode *root = new TreeNode(10);
    root->left = new TreeNode(5);
    root->right = new TreeNode(13);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(6);
    root->left->left->left = new TreeNode(2);
    root->left->left->right = new TreeNode(4);
    root->left->right->right = new TreeNode(9);
    root->right->left = new TreeNode(11);
    root->right->right = new TreeNode(14);

    cout << "Ceil of 8:  " << obj.findCeil(root, 8) << "\n";
    // Expected: 9

    cout << "Ceil of 11: " << obj.findCeil(root, 11) << "\n";
    // Expected: 11

    cout << "Ceil of 15: " << obj.findCeil(root, 15) << "\n";

    return 0;
}
