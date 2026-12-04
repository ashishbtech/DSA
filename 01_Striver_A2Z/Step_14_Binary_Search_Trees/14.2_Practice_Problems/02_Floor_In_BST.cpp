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
    void inorderHelper(TreeNode *root, int key, int &floorVal)
    {
        if (root == nullptr)
            return;

        inorderHelper(root->left, key, floorVal);
        if (root->val <= key)
        {
            floorVal = root->val;
        }
        else
        {
            // Inorder is sorted, so all remaining nodes are strictly greater than key
            return;
        }
        inorderHelper(root->right, key, floorVal);
    }

public:
    // APPROACH 1: Brute Force (Inorder Traversal)
    // Time Complexity: O(N) | Space Complexity: O(H)
    int findFloorBrute(TreeNode *root, int key)
    {
        int floorVal = -1;
        inorderHelper(root, key, floorVal);
        return floorVal;
    }

    // APPROACH 2: Optimal Iterative BST Walk
    // Time Complexity: O(H) | Space Complexity: O(1)
    int findFloor(TreeNode *root, int key)
    {
        int floorVal = -1;

        while (root != nullptr)
        {
            if (root->val == key)
            {
                floorVal = root->val;
                return floorVal;
            }

            if (key > root->val)
            {
                // Current node is a valid candidate; record it and try to tighten on the right
                floorVal = root->val;
                root = root->right;
            }
            else
            {
                // Current node is too large; look for smaller values on the left
                root = root->left;
            }
        }

        return floorVal;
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

    cout << "Floor of 8:  " << obj.findFloor(root, 8) << "\n";
    // Expected: 6

    cout << "Floor of 11: " << obj.findFloor(root, 11) << "\n";
    // Expected: 11

    cout << "Floor of 1:  " << obj.findFloor(root, 1) << "\n";
    // Expected: -1

    return 0;
}
