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
    void storeInorder(TreeNode *root, vector<TreeNode *> &inorder)
    {
        if (root == nullptr)
            return;
        storeInorder(root->left, inorder);
        inorder.push_back(root);
        storeInorder(root->right, inorder);
    }

    void inorderBetterHelper(TreeNode *root, int key, TreeNode *&pred, TreeNode *&succ)
    {
        if (root == nullptr)
            return;

        inorderBetterHelper(root->left, key, pred, succ);

        if (root->val < key)
        {
            pred = root;
        }
        else if (root->val > key && succ == nullptr)
        {
            succ = root;
            return;
        }

        inorderBetterHelper(root->right, key, pred, succ);
    }

public:
    // APPROACH 1: Brute Force (Inorder Vector)
    // Time Complexity: O(N) | Space Complexity: O(N)
    pair<TreeNode *, TreeNode *> findPredSuccBrute(TreeNode *root, int key)
    {
        vector<TreeNode *> inorder;
        storeInorder(root, inorder);

        TreeNode *pred = nullptr;
        TreeNode *succ = nullptr;

        for (TreeNode *node : inorder)
        {
            if (node->val < key)
            {
                pred = node;
            }
            else if (node->val > key)
            {
                succ = node;
                break;
            }
        }

        return {pred, succ};
    }

    // APPROACH 2: Better (On-the-Fly Inorder Traversal)
    // Time Complexity: O(N) | Space Complexity: O(H) stack space
    pair<TreeNode *, TreeNode *> findPredSuccBetter(TreeNode *root, int key)
    {
        TreeNode *pred = nullptr;
        TreeNode *succ = nullptr;
        inorderBetterHelper(root, key, pred, succ);
        return {pred, succ};
    }

    // APPROACH 3: Optimal Iterative Inorder Successor
    // Time Complexity: O(H) | Space Complexity: O(1)
    TreeNode *inorderSuccessor(TreeNode *root, int key)
    {
        TreeNode *successor = nullptr;
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            if (key >= curr->val)
            {
                curr = curr->right;
            }
            else
            {
                successor = curr;
                curr = curr->left;
            }
        }

        return successor;
    }

    // APPROACH 3: Optimal Iterative Inorder Predecessor
    // Time Complexity: O(H) | Space Complexity: O(1)
    TreeNode *inorderPredecessor(TreeNode *root, int key)
    {
        TreeNode *predecessor = nullptr;
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            if (key <= curr->val)
            {
                curr = curr->left;
            }
            else
            {
                predecessor = curr;
                curr = curr->right;
            }
        }

        return predecessor;
    }
};

void printResult(int key, TreeNode *pred, TreeNode *succ)
{
    cout << "Key " << key << " -> Predecessor: "
         << (pred ? to_string(pred->val) : "NULL")
         << " | Successor: "
         << (succ ? to_string(succ->val) : "NULL") << "\n";
}

int main()
{
    Solution obj;

    // Constructing the BST:
    //          5
    //        /   \
    //       3     7
    //      / \   / \
    //     2   4 6   9
    //    /         / \
    //   1         8   10
    TreeNode *root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(7);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    root->left->left->left = new TreeNode(1);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(9);
    root->right->right->left = new TreeNode(8);
    root->right->right->right = new TreeNode(10);

    printResult(8, obj.inorderPredecessor(root, 8), obj.inorderSuccessor(root, 8));
    // Expected: Predecessor: 7 | Successor: 9

    printResult(5, obj.inorderPredecessor(root, 5), obj.inorderSuccessor(root, 5));
    // Expected: Predecessor: 4 | Successor: 6

    printResult(10, obj.inorderPredecessor(root, 10), obj.inorderSuccessor(root, 10));
    // Expected: Predecessor: 9 | Successor: NULL

    printResult(1, obj.inorderPredecessor(root, 1), obj.inorderSuccessor(root, 1));
    // Expected: Predecessor: NULL | Successor: 2

    return 0;
}
