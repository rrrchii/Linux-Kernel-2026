#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h> // 提供 getpid()

typedef struct Node {
    int data;
    struct Node* next;
} Node;

// 建立隨機鏈結串列
Node* create_shuffled_list(size_t n) {
    if (n == 0) return NULL;
    Node* pool = (Node*)malloc(n * sizeof(Node));
    size_t* indices = (size_t*)malloc(n * sizeof(size_t));
    for (size_t i = 0; i < n; i++) {
        indices[i] = i;
        pool[i].data = (int)i;
    }
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        size_t temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }
    for (size_t i = 0; i < n - 1; i++) pool[indices[i]].next = &pool[indices[i+1]];
    pool[indices[n-1]].next = NULL;
    Node* head = &pool[indices[0]];
    free(indices);
    return head;
}

// 演算法 0: 一般遍歷
Node* find_mid_standard(Node* head, size_t n) {
    Node* curr = head;
    for (size_t i = 0; i < n / 2; i++) {
        curr = curr->next;
    }
    return curr;
}

// 演算法 1: 快慢指標
Node* find_mid_fast_slow(Node* head) {
    Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("用法: %s <數量> <模式: 0=一般, 1=快慢>\n", argv[0]);
        return 1;
    }

    size_t n = (size_t)atoll(argv[1]);
    int mode = atoi(argv[2]);

    // --- 階段 1：建立串列 (這部分不計入 Perf) ---
    Node* head = create_shuffled_list(n);
    
    printf("==========================================\n");
    printf("PID: %d\n", getpid());
    printf("串列建立完成 (N=%zu)\n", n);
    printf("請在另一個視窗啟動 perf (sudo perf stat -p %d ...)\n", getpid());
    printf("啟動後，回到這裡按 Enter 開始測試演算法。\n");
    printf("==========================================\n");
    
    getchar(); // 這裡會停住，等待你啟動 perf

    // --- 階段 2：執行測試演算法 ---
    Node* mid = NULL;
    if (mode == 0) {
        mid = find_mid_standard(head, n);
    } else {
        mid = find_mid_fast_slow(head);
    }

    if (mid) printf("測試結束。中點數據: %d\n", mid->data);
    
    return 0;
}
