#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class BSTIterator
{
private:
    stack<TreeNode *> st;
    bool reverse;

    void pushAll(TreeNode *node)
    {
        while (node != nullptr)
        {
            st.push(node);
            node = reverse ? node->right : node->left;
        }
    }

public:
    BSTIterator(TreeNode *root, bool isReverse) : reverse(isReverse)
    {
        pushAll(root);
    }

    int next()
    {
        TreeNode *curr = st.top();
        st.pop();
        if (!reverse)
        {
            pushAll(curr->right);
        }
        else
        {
            pushAll(curr->left);
        }
        return curr->val;
    }

    bool hasNext()
    {
        return !st.empty();
    }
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

public:
    // APPROACH 1: Brute Force (Inorder Array + Two Pointers)
    // Time Complexity: O(N) | Space Complexity: O(N)
    bool findTargetBrute(TreeNode *root, int k)
    {
        vector<int> inorder;
        storeInorder(root, inorder);

        int left = 0, right = (int)inorder.size() - 1;
        while (left < right)
        {
            int sum = inorder[left] + inorder[right];
            if (sum == k)
                return true;
            if (sum < k)
                left++;
            else
                right--;
        }
        return false;
    }

    // APPROACH 2: Optimal (Dual BST Iterator — Next & Before)
    // Time Complexity: O(N) | Space Complexity: O(H)
    bool findTarget(TreeNode *root, int k)
    {
        if (root == nullptr)
            return false;

        BSTIterator leftIt(root, false);
        BSTIterator rightIt(root, true);

        int i = leftIt.next();
        int j = rightIt.next();

        while (i < j)
        {
            if (i + j == k)
                return true;
            if (i + j < k)
            {
                i = leftIt.next();
            }
            else
            {
                j = rightIt.next();
            }
        }

        return false;
    }
};

int main()
{
    Solution obj;

    // Constructing the BST:
    //          5
    //        /   \
    //       3     6
    //      / \     \
    //     2   4     7
    TreeNode *root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(6);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    root->right->right = new TreeNode(7);

    cout << "Target 9  (Optimal): " << (obj.findTarget(root, 9) ? "True" : "False") << "\n";
    // Expected: True

    cout << "Target 28 (Optimal): " << (obj.findTarget(root, 28) ? "True" : "False") << "\n";
    // Expected: False

    cout << "Target 14 (Optimal): " << (obj.findTarget(root, 14) ? "True" : "False") << "\n";
    // Expected: False

    return 0;
}