
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();

        sort(nums.begin(), nums.end());

        long long ans = LLONG_MIN;

        long long x = nums[0], y = nums[1];
        long long a = nums[n-1], b = nums[n-2];

        ans = max(ans, 100000LL * x * y);
        ans = max(ans, 100000LL * a * b);

        ans = max(ans, -100000LL * x * a);
        ans = max(ans, -100000LL * x * b);
        ans = max(ans, -100000LL * y * a);
        ans = max(ans, -100000LL * y * b);

        if (n >= 4) {
            ans = max(ans, 1LL * nums[n-1] * nums[n-2] * nums[n-3]);
            ans = max(ans, 1LL * nums[n-1] * nums[0] * nums[1]);
        }

        return ans;
    }
};
