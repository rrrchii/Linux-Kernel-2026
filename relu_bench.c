#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define ARRAY_SIZE 10000000 // 增加到一千萬個數據，讓差異更明顯
#define ITERATIONS 10

// 版本 A：條件分支
float relu_branch(float x) {
    return (x < 0.0f) ? 0.0f : x;
}

// 版本 B：位元運算 (Branchless)
float relu_bitwise(float x) {
    union { float f; int32_t i; } u = {x};
    int32_t mask = u.i >> 31;
    u.i &= ~mask;
    return u.f;
}

// qsort 用的比較函數
int compare_float(const void *a, const void *b) {
    float fa = *(const float *)a;
    float fb = *(const float *)b;
    return (fa > fb) - (fa < fb);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <type: b|w> <data: r|s>\n", argv[0]);
        printf("Type: b = branch, w = bitwise\nData: r = random, s = sorted\n");
        return 1;
    }

    float *data = malloc(ARRAY_SIZE * sizeof(float));
    srand(time(NULL));

    // 初始化數據 (-100.0 ~ 100.0)
    for (int i = 0; i < ARRAY_SIZE; i++) {
        data[i] = ((float)rand() / (float)RAND_MAX) * 200.0f - 100.0f;
    }

    // 根據參數排序
    if (argv[2][0] == 's') {
        qsort(data, ARRAY_SIZE, sizeof(float), compare_float);
    }

    float sum = 0;
    char type = argv[1][0];

    // 開始測試核心循環
    for (int it = 0; it < ITERATIONS; it++) {
        for (int i = 0; i < ARRAY_SIZE; i++) {
            if (type == 'b') 
                sum += relu_branch(data[i]);
            else
                sum += relu_bitwise(data[i]);
        }
    }

    // 避免 sum 被優化掉
    printf("Result sum: %f\n", sum);
    free(data);
    return 0;
}
