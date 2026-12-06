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
    TreeNode *findLastRight(TreeNode *root)
    {
        while (root->right != nullptr)
        {
            root = root->right;
        }
        return root;
    }

    TreeNode *findMinNode(TreeNode *root)
    {
        while (root->left != nullptr)
        {
            root = root->left;
        }
        return root;
    }

    TreeNode *helper(TreeNode *root)
    {
        if (root->left == nullptr)
        {
            TreeNode *rightChild = root->right;
            delete root;
            return rightChild;
        }
        if (root->right == nullptr)
        {
            TreeNode *leftChild = root->left;
            delete root;
            return leftChild;
        }

        TreeNode *rightChild = root->right;
        TreeNode *lastRight = findLastRight(root->left);
        lastRight->right = rightChild;

        TreeNode *newRoot = root->left;
        delete root;
        return newRoot;
    }

public:
    // APPROACH 1: Recursive Deletion (Inorder Successor Replacement)
    // Time Complexity: O(H) | Space Complexity: O(H) stack space
    TreeNode *deleteNodeRecursive(TreeNode *root, int key)
    {
        if (root == nullptr)
            return nullptr;

        if (key < root->val)
        {
            root->left = deleteNodeRecursive(root->left, key);
        }
        else if (key > root->val)
        {
            root->right = deleteNodeRecursive(root->right, key);
        }
        else
        {
            if (root->left == nullptr)
            {
                TreeNode *temp = root->right;
                delete root;
                return temp;
            }
            if (root->right == nullptr)
            {
                TreeNode *temp = root->left;
                delete root;
                return temp;
            }

            // Replace value with inorder successor, then delete successor from right subtree
            TreeNode *succ = findMinNode(root->right);
            root->val = succ->val;
            root->right = deleteNodeRecursive(root->right, succ->val);
        }

        return root;
    }

    // APPROACH 2: Optimal Iterative Deletion (Striver's Pointer Rewiring)
    // Time Complexity: O(H) | Space Complexity: O(1)
    TreeNode *deleteNode(TreeNode *root, int key)
    {
        if (root == nullptr)
            return nullptr;

        if (root->val == key)
        {
            return helper(root);
        }

        TreeNode *dummy = root;
        while (root != nullptr)
        {
            if (root->val > key)
            {
                if (root->left != nullptr && root->left->val == key)
                {
                    root->left = helper(root->left);
                    break;
                }
                else
                {
                    root = root->left;
                }
            }
            else
            {
                if (root->right != nullptr && root->right->val == key)
                {
                    root->right = helper(root->right);
                    break;
                }
                else
                {
                    root = root->right;
                }
            }
        }

        return dummy;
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
    //          5
    //         / \
    //        3   6
    //       / \   \
    //      2   4   7
    TreeNode *root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(6);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    root->right->right = new TreeNode(7);

    cout << "Inorder before deletion: ";
    printInorder(root);
    cout << "\n";
    // Expected: 2 3 4 5 6 7

    root = obj.deleteNode(root, 3);
    cout << "Inorder after deleting 3: ";
    printInorder(root);
    cout << "\n";
    // Expected: 2 4 5 6 7

    root = obj.deleteNode(root, 5);
    cout << "Inorder after deleting root (5): ";
    printInorder(root);
    cout << "\n";
    // Expected: 2 4 6 7

    return 0;
}