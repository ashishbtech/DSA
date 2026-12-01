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
    // APPROACH 1: Recursive Search
    // Time Complexity: O(H) | Space Complexity: O(H) stack space
    TreeNode *searchBSTRecursive(TreeNode *root, int val)
    {
        if (root == nullptr || root->val == val)
        {
            return root;
        }
        return (val < root->val) ? searchBSTRecursive(root->left, val)
                                 : searchBSTRecursive(root->right, val);
    }

    // APPROACH 2: Optimal Iterative Search
    // Time Complexity: O(H) | Space Complexity: O(1)
    TreeNode *searchBST(TreeNode *root, int val)
    {
        while (root != nullptr && root->val != val)
        {
            root = (val < root->val) ? root->left : root->right;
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

    int target = 12;
    TreeNode *found = obj.searchBST(root, target);

    if (found != nullptr)
    {
        cout << "Found " << target << "! Subtree Inorder: ";
        printInorder(found);
        cout << "\n";
        // Expected: 10 12 13 14
    }
    else
    {
        cout << "Target " << target << " not found in BST.\n";
    }

    int missingTarget = 9;
    TreeNode *notFound = obj.searchBST(root, missingTarget);
    cout << "Search for " << missingTarget << ": "
         << (notFound != nullptr ? "Found" : "Not Found") << "\n";
    // Expected: Not Found

    return 0;
}