int cmp(const void* a, const void* b) {
    return *(int*) a - *(int*) b;
}

int threeSumClosest(int* nums, int numsSize, int target) {
    // 排序
    qsort(nums, numsSize, sizeof(int), cmp);

    int left = 0, right = 0;
    int curAdd = 0, ans = nums[0] + nums[1] + nums[2];
    // 三指標
    for (int i = 0; i < numsSize - 2; i++) {
        left = i + 1;
        right = numsSize - 1;
        
        // 兩指標
        while (left < right) {
            curAdd = nums[i] + nums[left] + nums[right];
            
            // 尋找最接近 target 的答案
            if (abs(curAdd - target) < abs(ans - target)) {
                ans = curAdd;
            }

            if (curAdd < target) {
                left++;
            }
            else if (curAdd > target) {
                right--;
            }
            else {
                return curAdd;
            }
        }
    }

    return ans;
}