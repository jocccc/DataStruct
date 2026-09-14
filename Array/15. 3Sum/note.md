# 15. 3Sum
## 想法：
將題目的三指標問題拆解成兩指標來解決，首先將陣列排序由小至大，使用外層 for 迴圈跑 i，內層 while 迴圈指標 left right 來遍歷。

順序不會變，我們都知道 `nums[i] <= nums[left] <= nums[right]`，**當三數相加大於 0 時，代表數字過大，將 right-- 來尋找相較 nums[right] 的更小數字查驗；當三數相加小於 0 時，代表數字過小，將 left++ 來尋找相較 nums[left] 的更大數字查驗。**

## qsort：
太久沒寫 C，qsort(arr, arrSize, sizeof(int), cmp)  
cmp(a, b) **由小排到大 return a - b；由大排到小 return b - a;**
 
## 去重複：
- 為了避免重複解出現，若當前 'nums[i] == nums[i-1]'，我們即可忽略此情況 continue 繼續查驗下一層。  
- 若當前 `nums[left] == nums[left-1]`，因為上一輪已經檢查過該數字與其他數字的組合了，所以可以忽略，我們將 left++。  
- 若當前 `nums[right] == nums[right+1]`，因為上一輪已經檢查過該數字與其他數字的組合了，所以可以忽略，我們將 right--。

## 剪枝優化：
由於陣列已排序過，當 nums[i] > 0，代表接下來的 nums[left]、nums[right] 都會大於 0，三數相加永遠大於零，所以可以直接使用 break 結束查驗。  
當 `nums[i] + nums[left] + nums[left+1] > 0` 代表接下來 left 在右移的過程三數相加永遠大於零，接下來換上更大的 nums[i] 也會永遠大於零，因此使用 break 結束迴圈。  
當 `nums[i] + nums[right] + nums[right-1] < 0` 代表接下來 right 在左移的過程三數相加將永遠小於零，需要換上更大的 nums[i] 來查驗，因此使用 continue。

## 動態記憶體配置：
複習指標＆記憶體配置。初始化記憶體以後當答案數量超過陣列長度，realloc 將容量提升一倍。