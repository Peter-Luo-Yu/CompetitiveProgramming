int minOperations(vector<int>& nums) {
    int n = nums.size();

    int ans = 0;

    set<pair<int, int>> st;
    for (int i = 0; i < n/2; i++) {
        if (nums[i] != nums[n - i - 1]) {
            int a = min(nums[i], nums[n - i - 1]);
            int b = max(nums[i], nums[n - i - 1]);
            st.insert({a, b});
        }
    }

    return st.size();



    }