#include <bits/stdc++.h>
using namespace std;

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// APPROACH 1: Brute Force (Precompute Full Inorder Array)
// Time: Constructor O(N), next() O(1), hasNext() O(1) | Space: O(N)
class BSTIteratorBrute
{
private:
    vector<int> inorder;
    int idx;

    void storeInorder(TreeNode *root)
    {
        if (root == nullptr)
            return;
        storeInorder(root->left);
        inorder.push_back(root->val);
        storeInorder(root->right);
    }

public:
    BSTIteratorBrute(TreeNode *root) : idx(0)
    {
        storeInorder(root);
    }

    int next()
    {
        return inorder[idx++];
    }

    bool hasNext()
    {
        return idx < (int)inorder.size();
    }
};

// APPROACH 2: Optimal (Controlled Iterative Inorder Stack)
// Time: next() O(1) amortized, hasNext() O(1) | Space: O(H)
class BSTIterator
{
private:
    stack<TreeNode *> st;

    void pushAllLeft(TreeNode *node)
    {
        while (node != nullptr)
        {
            st.push(node);
            node = node->left;
        }
    }

public:
    BSTIterator(TreeNode *root)
    {
        pushAllLeft(root);
    }

    int next()
    {
        TreeNode *curr = st.top();
        st.pop();
        if (curr->right != nullptr)
        {
            pushAllLeft(curr->right);
        }
        return curr->val;
    }

    bool hasNext()
    {
        return !st.empty();
    }
};

int main()
{
    // Constructing the BST:
    //          7
    //        /   \
    //       3    15
    //           /  \
    //          9   20
    TreeNode *root = new TreeNode(7);
    root->left = new TreeNode(3);
    root->right = new TreeNode(15);
    root->right->left = new TreeNode(9);
    root->right->right = new TreeNode(20);

    BSTIteratorBrute bruteIt(root);
    cout << "Brute Iterator:   ";
    while (bruteIt.hasNext())
    {
        cout << bruteIt.next() << " ";
    }
    cout << "\n";
    // Expected: 3 7 9 15 20

    BSTIterator optIt(root);
    cout << "Optimal Iterator: ";
    while (optIt.hasNext())
    {
        cout << optIt.next() << " ";
    }
    cout << "\n";
    // Expected: 3 7 9 15 20

    return 0;
}