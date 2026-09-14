int cmp (const void *a, const void *b) {
        return (*(int*)a - *(int*)b);
}

int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    // 排序
    qsort(nums, numsSize, sizeof(int), cmp);

    // 參數設定＆配置記憶體
    int left = 0, right = 0, curAdd = 0, capacity = 16;
    int** result = (int**) malloc(capacity * sizeof(int*));
    int ansCount = 0;

    // 三指標
    for (int i = 0; i < numsSize - 2; i++) {
        left = i + 1;
        right = numsSize - 1;

        // 剪枝
        if (nums[i] > 0) break;
        if (nums[i] + nums[left] + nums[left+1] > 0) break;
        if (nums[i] + nums[right] + nums[right-1] < 0) continue;

        // 忽略重複項
        if (i > 0 && nums[i] == nums[i-1]) continue;

        // 兩指標
        while (left < right) {
            curAdd = nums[i] + nums[left] + nums[right];

            if (curAdd < 0) {
                left++;
            }
            else if (curAdd >0) {
                right--;
            }
            else {
                // 配記憶體＆儲存
                if (ansCount >= capacity) {
                    capacity *= 2;
                    result = (int**) realloc (result, capacity * sizeof(int*));
                }
                result[ansCount] = (int*) malloc(3 * sizeof(int));
                result[ansCount][0] = nums[i];
                result[ansCount][1] = nums[left];
                result[ansCount][2] = nums[right];
                ansCount++;

                left++;
                right--;
                
                // 略過重複左右指標
                while (left < right && nums[left] == nums[left-1]) left++;
                while (right > left && nums[right] == nums[right+1]) right--;
            }
        }
    }

    // 回傳
    *returnSize = ansCount;
    *returnColumnSizes = (int*) malloc(ansCount * sizeof(int));
    for (int i = 0; i < ansCount; i++) {
        (*returnColumnSizes)[i] = 3;
    }

    return result;
}