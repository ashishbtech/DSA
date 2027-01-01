class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int n = nums.size();
        int count = 0;
        int major = NULL;

        for(int  i  =0 ;i<n; i++){
            if(count == 0){
                count =1;
                major = nums[i];
            }
            else if(nums[i] == major){
                count++;
            }
            else{
                count--;
            }
        }
        return major;
    }
};