#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    // OPTIMAL APPROACH: Verify Strictly Increasing Order
    // Time Complexity: O(N) | Space Complexity: O(1)
    bool isBSTTraversal(vector<int> &arr)
    {
        for (int i = 1; i < arr.size(); i++)
        {

            if (arr[i] <= arr[i - 1])
            {
                return false;
            }
        }
        return true;
    }
};

int main()
{
    Solution obj;

    vector<int> validInorder = {1, 2, 3, 5, 8, 10};
    vector<int> invalidDuplicate = {1, 2, 2, 5, 8};
    vector<int> invalidOrder = {1, 4, 3, 5, 8};

    cout << "validInorder:     " << (obj.isBSTTraversal(validInorder) ? "True" : "False") << "\n";
    // Expected: True

    cout << "invalidDuplicate: " << (obj.isBSTTraversal(invalidDuplicate) ? "True" : "False") << "\n";
    // Expected: False

    cout << "invalidOrder:     " << (obj.isBSTTraversal(invalidOrder) ? "True" : "False") << "\n";
    // Expected: False

    return 0;
}
