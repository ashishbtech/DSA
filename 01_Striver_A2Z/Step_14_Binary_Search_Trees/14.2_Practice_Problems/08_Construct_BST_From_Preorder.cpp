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
    void insertIterative(TreeNode *root, int val)
    {
        TreeNode *curr = root;
        while (true)
        {
            if (val < curr->val)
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
            else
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
        }
    }

    TreeNode *buildFromPreIn(vector<int> &preorder, int preStart, int preEnd,
                             vector<int> &inorder, int inStart, int inEnd,
                             unordered_map<int, int> &inMap)
    {
        if (preStart > preEnd || inStart > inEnd)
            return nullptr;

        TreeNode *root = new TreeNode(preorder[preStart]);
        int inRoot = inMap[root->val];
        int numsLeft = inRoot - inStart;

        root->left = buildFromPreIn(preorder, preStart + 1, preStart + numsLeft,
                                    inorder, inStart, inRoot - 1, inMap);
        root->right = buildFromPreIn(preorder, preStart + numsLeft + 1, preEnd,
                                     inorder, inRoot + 1, inEnd, inMap);

        return root;
    }

    TreeNode *buildWithBound(vector<int> &preorder, int &i, int upperBound)
    {
        if (i == preorder.size() || preorder[i] > upperBound)
        {
            return nullptr;
        }

        TreeNode *root = new TreeNode(preorder[i++]);
        root->left = buildWithBound(preorder, i, root->val);
        root->right = buildWithBound(preorder, i, upperBound);

        return root;
    }

public:
    // APPROACH 1: Brute Force (Repeated BST Insertion)
    // Time Complexity: O(N^2) worst case | Space Complexity: O(1) auxiliary
    TreeNode *bstFromPreorderBrute(vector<int> &preorder)
    {
        if (preorder.empty())
            return nullptr;

        TreeNode *root = new TreeNode(preorder[0]);
        for (int i = 1; i < preorder.size(); i++)
        {
            insertIterative(root, preorder[i]);
        }
        return root;
    }

    // APPROACH 2: Better (Sort Preorder to get Inorder + Pre/In Construction)
    // Time Complexity: O(N log N) | Space Complexity: O(N)
    TreeNode *bstFromPreorderBetter(vector<int> &preorder)
    {
        if (preorder.empty())
            return nullptr;

        vector<int> inorder = preorder;
        sort(inorder.begin(), inorder.end());

        unordered_map<int, int> inMap;
        for (int i = 0; i < inorder.size(); i++)
        {
            inMap[inorder[i]] = i;
        }

        return buildFromPreIn(preorder, 0, preorder.size() - 1,
                              inorder, 0, inorder.size() - 1, inMap);
    }

    // APPROACH 3: Optimal (Upper Bound Recursion)
    // Time Complexity: O(N) | Space Complexity: O(H) stack space
    TreeNode *bstFromPreorder(vector<int> &preorder)
    {
        int i = 0;
        return buildWithBound(preorder, i, INT_MAX);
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

void printPreorder(TreeNode *root)
{
    if (root == nullptr)
        return;
    cout << root->val << " ";
    printPreorder(root->left);
    printPreorder(root->right);
}

int main()
{
    Solution obj;

    vector<int> preorder = {8, 5, 1, 7, 10, 12};

    // Constructed BST:
    //          8
    //        /   \
    //       5    10
    //      / \     \
    //     1   7    12
    TreeNode *root = obj.bstFromPreorder(preorder);

    cout << "Reconstructed Preorder: ";
    printPreorder(root);
    cout << "\n";
    // Expected: 8 5 1 7 10 12

    cout << "Reconstructed Inorder:  ";
    printInorder(root);
    cout << "\n";
    // Expected: 1 5 7 8 10 12

    return 0;
}