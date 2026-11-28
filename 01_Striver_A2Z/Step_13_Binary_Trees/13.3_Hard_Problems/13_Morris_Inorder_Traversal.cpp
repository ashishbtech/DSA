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
    // OPTIMAL APPROACH: Morris Inorder Traversal (Threaded Binary Tree)
    // Time Complexity: O(N) amortized | Space Complexity: O(1) auxiliary
    vector<int> getInorder(TreeNode *root)
    {
        vector<int> inorder;
        TreeNode *curr = root;

        while (curr != nullptr)
        {
            // Case 1: No left child -> record current node and move right
            if (curr->left == nullptr)
            {
                inorder.push_back(curr->val);
                curr = curr->right;
            }
            else
            {
                // Case 2: Find the rightmost node in the left subtree (inorder predecessor)
                TreeNode *prev = curr->left;
                while (prev->right != nullptr && prev->right != curr)
                {
                    prev = prev->right;
                }

                if (prev->right == nullptr)
                {
                    // First visit: create thread and move left (do NOT record yet)
                    prev->right = curr;
                    curr = curr->left;
                }
                else
                {
                    // Second visit: left subtree is done -> cut thread, record root (Inorder), move right
                    prev->right = nullptr;
                    inorder.push_back(curr->val);
                    curr = curr->right;
                }
            }
        }

        return inorder;
    }
};

int main()
{
    Solution obj;

    // Constructing the tree:
    //         1
    //        / \
    //       2   3
    //      / \
    //     4   5
    //          \
    //           6
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);
    root->left->right->right = new TreeNode(6);

    vector<int> result = obj.getInorder(root);

    cout << "Morris Inorder Traversal: ";
    for (int val : result)
    {
        cout << val << " ";
    }
    cout << "\n";
    // Expected: 4 2 5 6 1 3

    return 0;
}