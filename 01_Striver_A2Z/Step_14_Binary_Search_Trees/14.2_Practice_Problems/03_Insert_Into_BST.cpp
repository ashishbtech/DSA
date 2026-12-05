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
    // APPROACH 1: Recursive Insertion
    // Time Complexity: O(H) | Space Complexity: O(H) stack space
    TreeNode *insertIntoBSTRecursive(TreeNode *root, int val)
    {
        if (root == nullptr)
        {
            return new TreeNode(val);
        }

        if (val < root->val)
        {
            root->left = insertIntoBSTRecursive(root->left, val);
        }
        else
        {
            root->right = insertIntoBSTRecursive(root->right, val);
        }

        return root;
    }

    // APPROACH 2: Optimal Iterative Insertion
    // Time Complexity: O(H) | Space Complexity: O(1)
    TreeNode *insertIntoBST(TreeNode *root, int val)
    {
        if (root == nullptr)
        {
            return new TreeNode(val);
        }

        TreeNode *curr = root;
        while (true)
        {
            if (curr->val <= val)
            {
                if (curr->right != nullptr)
                {
                    curr = curr->right;
                }
                else
                {
                    curr->right = new TreeNode(val);
                    break;
                }
            }
            else
            {
                if (curr->left != nullptr)
                {
                    curr = curr->left;
                }
                else
                {
                    curr->left = new TreeNode(val);
                    break;
                }
            }
        }

        return root;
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

    // Constructing the BST:
    //          4
    //         / \
    //        2   7
    //       / \
    //      1   3
    TreeNode *root = new TreeNode(4);
    root->left = new TreeNode(2);
    root->right = new TreeNode(7);
    root->left->left = new TreeNode(1);
    root->left->right = new TreeNode(3);

    cout << "Inorder before inserting 5: ";
    printInorder(root);
    cout << "\n";
    // Expected: 1 2 3 4 7

    root = obj.insertIntoBST(root, 5);

    cout << "Inorder after inserting 5:  ";
    printInorder(root);
    cout << "\n";
    // Expected: 1 2 3 4 5 7

    return 0;
}