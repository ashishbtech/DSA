#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

struct NodeValue
{
    long long minNode;
    long long maxNode;
    int maxSize;

    NodeValue(long long minVal, long long maxVal, int size)
        : minNode(minVal), maxNode(maxVal), maxSize(size) {}
};

class Solution
{
private:
    bool isValidBST(TreeNode *root, long long minVal, long long maxVal)
    {
        if (root == nullptr)
            return true;
        if (root->val <= minVal || root->val >= maxVal)
            return false;

        return isValidBST(root->left, minVal, root->val) &&
               isValidBST(root->right, root->val, maxVal);
    }

    int countNodes(TreeNode *root)
    {
        if (root == nullptr)
            return 0;
        return 1 + countNodes(root->left) + countNodes(root->right);
    }

    NodeValue largestBstHelper(TreeNode *root)
    {
        if (root == nullptr)
        {
            return NodeValue(LLONG_MAX, LLONG_MIN, 0);
        }

        NodeValue left = largestBstHelper(root->left);
        NodeValue right = largestBstHelper(root->right);

        if (left.maxNode < root->val && root->val < right.minNode)
        {
            return NodeValue(
                min((long long)root->val, left.minNode),
                max((long long)root->val, right.maxNode),
                left.maxSize + right.maxSize + 1);
        }

        return NodeValue(LLONG_MIN, LLONG_MAX, max(left.maxSize, right.maxSize));
    }

public:
    // APPROACH 1: Brute Force (Validate BST at Every Node)
    // Time Complexity: O(N^2) worst case | Space Complexity: O(H)
    int largestBstBrute(TreeNode *root)
    {
        if (root == nullptr)
            return 0;

        if (isValidBST(root, LLONG_MIN, LLONG_MAX))
        {
            return countNodes(root);
        }

        return max(largestBstBrute(root->left), largestBstBrute(root->right));
    }

    // APPROACH 2: Optimal (Postorder Bottom-Up NodeValue)
    // Time Complexity: O(N) | Space Complexity: O(H)
    int largestBst(TreeNode *root)
    {
        return largestBstHelper(root).maxSize;
    }
};

int main()
{
    Solution obj;

    // Constructing the Binary Tree:
    //            20
    //          /    \
    //        15      40
    //       /  \    /  \
    //     14   18  30   60
    //       \  / \     /
    //       17 16 19  50

    TreeNode *root = new TreeNode(20);
    root->left = new TreeNode(15);
    root->right = new TreeNode(40);
    root->left->left = new TreeNode(14);
    root->left->right = new TreeNode(18);
    root->left->left->right = new TreeNode(17);
    root->left->right->left = new TreeNode(16);
    root->left->right->right = new TreeNode(19);
    root->right->left = new TreeNode(30);
    root->right->right = new TreeNode(60);
    root->right->right->left = new TreeNode(50);

    cout << "Largest BST Size (Brute):   " << obj.largestBstBrute(root) << "\n";
    cout << "Largest BST Size (Optimal): " << obj.largestBst(root) << "\n";
    // Expected: 4 (Subtree rooted at 40: {30, 40, 50, 60})

    return 0;
}