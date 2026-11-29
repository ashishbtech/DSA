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
    void flattenHelper(TreeNode *root, TreeNode *&prev)
    {
        if (root == nullptr)
            return;

        // Reverse Postorder: Right -> Left -> Root
        flattenHelper(root->right, prev);
        flattenHelper(root->left, prev);

        root->right = prev;
        root->left = nullptr;
        prev = root;
    }

public:
    // APPROACH 1: Recursive (Reverse Postorder)
    // Time Complexity: O(N) | Space Complexity: O(H) stack space
    void flattenRecursive(TreeNode *root)
    {
        TreeNode *prev = nullptr;
        flattenHelper(root, prev);
    }

    // APPROACH 2: Iterative (Explicit Stack)
    // Time Complexity: O(N) | Space Complexity: O(H) stack space
    void flattenStack(TreeNode *root)
    {
        if (root == nullptr)
            return;

        stack<TreeNode *> st;
        st.push(root);

        while (!st.empty())
        {
            TreeNode *curr = st.top();
            st.pop();

            // Push right first so left is processed immediately next
            if (curr->right != nullptr)
                st.push(curr->right);
            if (curr->left != nullptr)
                st.push(curr->left);

            if (!st.empty())
            {
                curr->right = st.top();
            }
            curr->left = nullptr;
        }
    }

    // APPROACH 3: Optimal (Morris-Style In-Place Threading)
    // Time Complexity: O(N) | Space Complexity: O(1) auxiliary
    void flatten(TreeNode *root)
    {
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            if (curr->left != nullptr)
            {
                // Find the rightmost node in the left subtree
                TreeNode *prev = curr->left;
                while (prev->right != nullptr)
                {
                    prev = prev->right;
                }

                // Stitch the right subtree onto that rightmost node
                prev->right = curr->right;

                // Swing the left subtree over to the right and clear left
                curr->right = curr->left;
                curr->left = nullptr;
            }

            curr = curr->right;
        }
    }
};

void printFlattenedList(TreeNode *root)
{
    TreeNode *curr = root;
    while (curr != nullptr)
    {
        cout << curr->val;
        if (curr->right != nullptr)
            cout << " -> ";
        curr = curr->right;
    }
    cout << " -> NULL\n";
}

int main()
{
    Solution obj;

    // Constructing the tree:
    //         1
    //        / \
    //       2   5
    //      / \   \
    //     3   4   6
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(5);
    root->left->left = new TreeNode(3);
    root->left->right = new TreeNode(4);
    root->right->right = new TreeNode(6);

    obj.flatten(root);

    cout << "Flattened Linked List (Optimal O(1) Space): ";
    printFlattenedList(root);
    // Expected: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> NULL

    return 0;
}