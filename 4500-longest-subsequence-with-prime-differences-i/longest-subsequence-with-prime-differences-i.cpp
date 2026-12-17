class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {
        int n=nums.size();
        if(n&1==0){return n/2;}
        return (n+1)/2;
    }
};