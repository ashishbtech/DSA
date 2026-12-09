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
    // APPROACH 1: Brute Force (Generic Binary Tree LCA)
    // Time Complexity: O(N) | Space Complexity: O(H) stack space
    TreeNode *lowestCommonAncestorBrute(TreeNode *root, TreeNode *p, TreeNode *q)
    {
        if (root == nullptr || root == p || root == q)
        {
            return root;
        }

        TreeNode *left = lowestCommonAncestorBrute(root->left, p, q);
        TreeNode *right = lowestCommonAncestorBrute(root->right, p, q);

        if (left == nullptr)
            return right;
        if (right == nullptr)
            return left;
        return root;
    }

    // APPROACH 2: Better (Recursive BST Split Point)
    // Time Complexity: O(H) | Space Complexity: O(H) stack space
    TreeNode *lowestCommonAncestorRecursive(TreeNode *root, TreeNode *p, TreeNode *q)
    {
        if (root == nullptr)
            return nullptr;

        int currVal = root->val;
        if (currVal < p->val && currVal < q->val)
        {
            return lowestCommonAncestorRecursive(root->right, p, q);
        }
        if (currVal > p->val && currVal > q->val)
        {
            return lowestCommonAncestorRecursive(root->left, p, q);
        }

        return root;
    }

    // APPROACH 3: Optimal (Iterative BST Split Point)
    // Time Complexity: O(H) | Space Complexity: O(1)
    TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q)
    {
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            if (curr->val < p->val && curr->val < q->val)
            {
                curr = curr->right;
            }
            else if (curr->val > p->val && curr->val > q->val)
            {
                curr = curr->left;
            }
            else
            {
                return curr;
            }
        }

        return nullptr;
    }
};

int main()
{
    Solution obj;

    // Constructing the BST:
    //          6
    //        /   \
    //       2     8
    //      / \   / \
    //     0   4 7   9
    //        / \
    //       3   5
    TreeNode *root = new TreeNode(6);
    root->left = new TreeNode(2);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(0);
    root->left->right = new TreeNode(4);
    root->left->right->left = new TreeNode(3);
    root->left->right->right = new TreeNode(5);
    root->right->left = new TreeNode(7);
    root->right->right = new TreeNode(9);

    TreeNode *p1 = root->left;  // Node 2
    TreeNode *q1 = root->right; // Node 8
    cout << "LCA(2, 8): " << obj.lowestCommonAncestor(root, p1, q1)->val << "\n";
    // Expected: 6

    TreeNode *p2 = root->left;        // Node 2
    TreeNode *q2 = root->left->right; // Node 4
    cout << "LCA(2, 4): " << obj.lowestCommonAncestor(root, p2, q2)->val << "\n";
    // Expected: 2

    TreeNode *p3 = root->left->right->left;  // Node 3
    TreeNode *q3 = root->left->right->right; // Node 5
    cout << "LCA(3, 5): " << obj.lowestCommonAncestor(root, p3, q3)->val << "\n";
    // Expected: 4

    //testing something
    return 0;
}