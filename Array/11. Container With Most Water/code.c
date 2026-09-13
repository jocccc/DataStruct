int maxArea(int* height, int heightSize) {
    // 初始化變數
    int left = 0, right = heightSize - 1;
    int area = 0, h = 0, w = 0;

    // 遍歷找最大面積
    while (left != right) {
        // 儲存邊長與高
        w = right - left;
        h = height[left] < height[right] ? height[left] : height[right];

        // 更新最大面積
        if (w * h > area) {
            area = w * h;
        } 
        
        // 更新左右指標
        if (height[left] <= height[right]) {
            left++;
        } else if (height[left] >= height[right]) {
            right--;
        }
    }

    return area;
}