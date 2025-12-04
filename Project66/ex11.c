#include <stdio.h>
#include <stdlib.h>

#define MAX_N 100000

/* 비교 횟수 타입 */
typedef long CmpType;

/********************************
 * 1. 비정렬 배열 (순차 탐색)
 ********************************/
typedef struct {
    int data[MAX_N];
    int size;
} UnsortedArray;

/* 순차 탐색 */
int ua_search(UnsortedArray* a, int key, CmpType* cmp) {
    int i;
    for (i = 0; i < a->size; i++) {
        (*cmp)++;  /* key == data[i] 비교 */
        if (a->data[i] == key) return i;
    }
    return -1;
}

/* 삽입: 그냥 뒤에 붙이기 (비교 없음) */
void ua_insert(UnsortedArray* a, int key, CmpType* cmp) {
    (void)cmp; /* 경고 방지 */
    if (a->size >= MAX_N) return;
    a->data[a->size] = key;
    a->size++;
}

/* 삭제: 찾은 인덱스에 마지막 원소 덮기 (순서 상관X) */
int ua_delete(UnsortedArray* a, int key, CmpType* cmp) {
    int idx = ua_search(a, key, cmp);
    if (idx == -1) return 0;
    a->data[idx] = a->data[a->size - 1];
    a->size--;
    return 1;
}

/********************************
 * 2. 정렬 배열 (이진 탐색)
 ********************************/
typedef struct {
    int data[MAX_N];
    int size;
} SortedArray;

/* 이진 탐색 */
int sa_search(SortedArray* a, int key, CmpType* cmp) {
    int l = 0;
    int r = a->size - 1;

    while (l <= r) {
        int m = (l + r) / 2;

        (*cmp)++; /* key == data[m] */
        if (key == a->data[m]) return m;

        (*cmp)++; /* key < data[m] */
        if (key < a->data[m]) {
            r = m - 1;
        }
        else {  /* key > data[m] */
            l = m + 1;
        }
    }
    return -1;
}

/* 정렬 삽입: 위치 찾아서 뒤로 밀기 */
void sa_insert(SortedArray* a, int key, CmpType* cmp) {
    int l, r, m, pos;

    if (a->size >= MAX_N) return;

    l = 0;
    r = a->size - 1;
    pos = a->size;

    while (l <= r) {
        m = (l + r) / 2;

        (*cmp)++; /* key == data[m] */
        if (key == a->data[m]) {
            /* 중복은 삽입 안 한다고 가정 */
            return;
        }

        (*cmp)++; /* key < data[m] */
        if (key < a->data[m]) {
            pos = m;
            r = m - 1;
        }
        else { /* key > data[m] */
            l = m + 1;
        }
    }

    /* 뒤에서부터 한 칸씩 밀기 */
    for (m = a->size; m > pos; m--) {
        a->data[m] = a->data[m - 1];
    }
    a->data[pos] = key;
    a->size++;
}

/* 삭제: 이진탐색으로 찾고 한 칸씩 앞으로 당기기 */
int sa_delete(SortedArray* a, int key, CmpType* cmp) {
    int idx, i;
    idx = sa_search(a, key, cmp);
    if (idx == -1) return 0;

    for (i = idx; i < a->size - 1; i++) {
        a->data[i] = a->data[i + 1];
    }
    a->size--;
    return 1;
}

/********************************
 * 3. AVL 트리
 ********************************/
typedef struct AVLNode {
    int key;
    int height;
    struct AVLNode* left;
    struct AVLNode* right;
} AVLNode;

int avl_height(AVLNode* n) {
    if (n == NULL) return 0;
    return n->height;
}

int avl_max(int a, int b) {
    return (a > b) ? a : b;
}

AVLNode* avl_new_node(int key) {
    AVLNode* n = (AVLNode*)malloc(sizeof(AVLNode));
    if (n == NULL) return NULL;
    n->key = key;
    n->height = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

/* 오른쪽 회전 */
AVLNode* avl_rotate_right(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = avl_max(avl_height(y->left), avl_height(y->right)) + 1;
    x->height = avl_max(avl_height(x->left), avl_height(x->right)) + 1;

    return x;
}

/* 왼쪽 회전 */
AVLNode* avl_rotate_left(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = avl_max(avl_height(x->left), avl_height(x->right)) + 1;
    y->height = avl_max(avl_height(y->left), avl_height(y->right)) + 1;

    return y;
}

int avl_get_balance(AVLNode* n) {
    if (n == NULL) return 0;
    return avl_height(n->left) - avl_height(n->right);
}

/* 검색 */
AVLNode* avl_search(AVLNode* root, int key, CmpType* cmp) {
    if (root == NULL) return NULL;

    (*cmp)++; /* key == root->key */
    if (key == root->key) return root;

    (*cmp)++; /* key < root->key */
    if (key < root->key)
        return avl_search(root->left, key, cmp);
    else
        return avl_search(root->right, key, cmp);
}

/* 삽입 */
AVLNode* avl_insert(AVLNode* node, int key, CmpType* cmp) {
    int balance;

    if (node == NULL) {
        return avl_new_node(key);
    }

    (*cmp)++; /* key < node->key */
    if (key < node->key) {
        node->left = avl_insert(node->left, key, cmp);
    }
    else {
        (*cmp)++; /* key > node->key */
        if (key > node->key) {
            node->right = avl_insert(node->right, key, cmp);
        }
        else {
            /* key == node->key → 중복 무시 */
            return node;
        }
    }

    node->height = 1 + avl_max(avl_height(node->left), avl_height(node->right));
    balance = avl_get_balance(node);

    /* LL */
    if (balance > 1 && key < node->left->key)
        return avl_rotate_right(node);

    /* RR */
    if (balance < -1 && key > node->right->key)
        return avl_rotate_left(node);

    /* LR */
    if (balance > 1 && key > node->left->key) {
        node->left = avl_rotate_left(node->left);
        return avl_rotate_right(node);
    }

    /* RL */
    if (balance < -1 && key < node->right->key) {
        node->right = avl_rotate_right(node->right);
        return avl_rotate_left(node);
    }

    return node;
}

/* 최소값 노드 (삭제용) */
AVLNode* avl_min_value_node(AVLNode* node) {
    AVLNode* curr = node;
    while (curr != NULL && curr->left != NULL)
        curr = curr->left;
    return curr;
}

/* 삭제 */
AVLNode* avl_delete(AVLNode* root, int key, CmpType* cmp) {
    int balance;
    AVLNode* temp;

    if (root == NULL) return NULL;

    (*cmp)++; /* key < root->key */
    if (key < root->key) {
        root->left = avl_delete(root->left, key, cmp);
    }
    else {
        (*cmp)++; /* key > root->key */
        if (key > root->key) {
            root->right = avl_delete(root->right, key, cmp);
        }
        else {
            /* key == root->key → 삭제 대상 */
            if (root->left == NULL || root->right == NULL) {
                temp = (root->left != NULL) ? root->left : root->right;
                if (temp == NULL) {
                    temp = root;
                    root = NULL;
                }
                else {
                    *root = *temp;
                }
                free(temp);
            }
            else {
                temp = avl_min_value_node(root->right);
                root->key = temp->key;
                root->right = avl_delete(root->right, temp->key, cmp);
            }
        }
    }

    if (root == NULL) return NULL;

    root->height = 1 + avl_max(avl_height(root->left), avl_height(root->right));
    balance = avl_get_balance(root);

    /* LL */
    if (balance > 1 && avl_get_balance(root->left) >= 0)
        return avl_rotate_right(root);

    /* LR */
    if (balance > 1 && avl_get_balance(root->left) < 0) {
        root->left = avl_rotate_left(root->left);
        return avl_rotate_right(root);
    }

    /* RR */
    if (balance < -1 && avl_get_balance(root->right) <= 0)
        return avl_rotate_left(root);

    /* RL */
    if (balance < -1 && avl_get_balance(root->right) > 0) {
        root->right = avl_rotate_right(root->right);
        return avl_rotate_left(root);
    }

    return root;
}

/* 중위순회 (디버깅용) */
void avl_inorder(AVLNode* root) {
    if (root == NULL) return;
    avl_inorder(root->left);
    printf("%d ", root->key);
    avl_inorder(root->right);
}

/********************************
 * main: 테스트
 ********************************/
int main(void) {
    UnsortedArray ua;
    SortedArray sa;
    AVLNode* root;
    int keys[] = { 30, 10, 20, 40, 50 };
    int n;
    int search_key;
    int delete_key;
    int i;
    int idx;
    int ok;
    CmpType cmp;
    AVLNode* found;

    ua.size = 0;
    sa.size = 0;
    root = NULL;

    n = (int)(sizeof(keys) / sizeof(keys[0]));
    search_key = 20;
    delete_key = 30;

    printf("=== Unsorted Array (순차 탐색) ===\n");
    for (i = 0; i < n; i++) {
        cmp = 0;
        ua_insert(&ua, keys[i], &cmp);
        printf("Insert %d: comparisons = %ld\n", keys[i], cmp);
    }

    cmp = 0;
    idx = ua_search(&ua, search_key, &cmp);
    printf("Search %d: index = %d, comparisons = %ld\n",
        search_key, idx, cmp);

    cmp = 0;
    ok = ua_delete(&ua, delete_key, &cmp);
    printf("Delete %d: success = %d, comparisons = %ld\n\n",
        delete_key, ok, cmp);

    printf("=== Sorted Array (이진 탐색) ===\n");
    for (i = 0; i < n; i++) {
        cmp = 0;
        sa_insert(&sa, keys[i], &cmp);
        printf("Insert %d: comparisons = %ld\n", keys[i], cmp);
    }

    cmp = 0;
    idx = sa_search(&sa, search_key, &cmp);
    printf("Search %d: index = %d, comparisons = %ld\n",
        search_key, idx, cmp);

    cmp = 0;
    ok = sa_delete(&sa, delete_key, &cmp);
    printf("Delete %d: success = %d, comparisons = %ld\n\n",
        delete_key, ok, cmp);

    printf("=== AVL Tree ===\n");
    for (i = 0; i < n; i++) {
        cmp = 0;
        root = avl_insert(root, keys[i], &cmp);
        printf("Insert %d: comparisons = %ld\n", keys[i], cmp);
    }

    cmp = 0;
    found = avl_search(root, search_key, &cmp);
    printf("Search %d: %s, comparisons = %ld\n",
        search_key, (found != NULL ? "found" : "not found"), cmp);

    cmp = 0;
    root = avl_delete(root, delete_key, &cmp);
    printf("Delete %d: comparisons = %ld\n", delete_key, cmp);

    printf("\nAVL inorder: ");
    avl_inorder(root);
    printf("\n");

    return 0;
}
