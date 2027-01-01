class Solution {
public:
    vector<int> majorityElementTwo(vector<int>& nums) {
        int n = nums.size();

        int major1 = NULL;
        int count2 = 0;
        int major2 = NULL;
        int count1 =0;
        int freq = floor(n/3);

        for(int i = 0; i<n; i++){
            if(nums[i] == major1){
                count1++;
            }
            else if(nums[i] == major2){
                count2++;
            }
            else if(count1 == 0){
                major1 = nums[i];
                count1 = 1;
            }
            else if(count2 == 0){
                major2 = nums[i];
                count2 = 1;
            }
            else{
                count1--;
                count2--;
            }
        }
        vector<int> res;
        count1= 0, count2 =0;
        for(int num : nums){
            if(num == major1){
                count1++;
            }
            else if(num == major2){
                count2++;
            }
        }
        if(count1 > floor(n/3)) res.push_back(major1);
        if(count2 > floor(n/3)) res.push_back(major2);

        return res;
    }
};