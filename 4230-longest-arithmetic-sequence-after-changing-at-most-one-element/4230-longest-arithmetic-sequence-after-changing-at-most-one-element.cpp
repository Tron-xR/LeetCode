
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Step 1: Calculate left DP
        for (int i = 1; i < n; i++) {
            left[i] = 2;

            if (i >= 2 &&
                nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        // Step 2: Calculate right DP
        for (int i = n - 2; i >= 0; i--) {
            right[i] = 2;

            if (i + 2 < n &&
                nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        // Step 3: Find maximum without modification
        int ans = 1;

        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);
        }

        // Step 4: Change first or last element
        ans = max(ans, right[1] + 1);
        ans = max(ans, left[n - 2] + 1);

        // Step 5: Try changing every middle element
        for (int i = 1; i < n - 1; i++) {

            // Option 1: Extend only left side
            ans = max(ans, left[i - 1] + 1);

            // Option 2: Extend only right side
            ans = max(ans, right[i + 1] + 1);

            // Option 3: Connect both sides
            long long sum = (long long)nums[i - 1] + nums[i + 1];

            if (sum % 2 == 0) {

                long long d = (nums[i + 1] - (long long)nums[i - 1]) / 2;

                int l = 1, r = 1;

                if (i >= 2 &&
                    (long long)nums[i - 1] - nums[i - 2] == d) {
                    l = left[i - 1];
                }

                if (i + 2 < n &&
                    (long long)nums[i + 2] - nums[i + 1] == d) {
                    r = right[i + 1];
                }

                ans = max(ans, l + 1 + r);
            }
        }

        return min(ans, n);
    }
};
