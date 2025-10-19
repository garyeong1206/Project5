#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define MAXVAL 10000

typedef struct BSTNode {
    int key;
    struct BSTNode* left, * right;
} BSTNode;

BSTNode* bst_insert(BSTNode* root, int key) {
    if (!root) {
        BSTNode* n = (BSTNode*)malloc(sizeof(BSTNode));
        n->key = key; n->left = n->right = NULL;
        return n;
    }
    if (key < root->key) root->left = bst_insert(root->left, key);
    else root->right = bst_insert(root->right, key);
    return root;
}

int bst_search_count(BSTNode* root, int target) {
    int c = 0;
    while (root) {
        c++;
        if (root->key == target) return c;
        else if (target < root->key) root = root->left;
        else root = root->right;
    }
    return c;
}

void bst_free(BSTNode* r) {
    if (!r) return;
    bst_free(r->left);
    bst_free(r->right);
    free(r);
}

typedef struct AVLNode {
    int key;
    struct AVLNode* left, * right;
    int height;
} AVLNode;

int h(AVLNode* n) { return n ? n->height : 0; }

AVLNode* new_avl(int key) {
    AVLNode* n = (AVLNode*)malloc(sizeof(AVLNode));
    n->key = key; n->left = n->right = NULL; n->height = 1;
    return n;
}

AVLNode* rotate_right(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* t = x->right;
    x->right = y;
    y->left = t;
    y->height = (h(y->left) > h(y->right) ? h(y->left) : h(y->right)) + 1;
    x->height = (h(x->left) > h(x->right) ? h(x->left) : h(x->right)) + 1;
    return x;
}

AVLNode* rotate_left(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* t = y->left;
    y->left = x;
    x->right = t;
    x->height = (h(x->left) > h(x->right) ? h(x->left) : h(x->right)) + 1;
    y->height = (h(y->left) > h(y->right) ? h(y->left) : h(y->right)) + 1;
    return y;
}

int bal(AVLNode* n) { return n ? h(n->left) - h(n->right) : 0; }

AVLNode* avl_insert(AVLNode* n, int key) {
    if (!n) return new_avl(key);
    if (key < n->key) n->left = avl_insert(n->left, key);
    else n->right = avl_insert(n->right, key);
    n->height = (h(n->left) > h(n->right) ? h(n->left) : h(n->right)) + 1;
    int b = bal(n);
    if (b > 1 && key < n->left->key) return rotate_right(n);
    if (b < -1 && key > n->right->key) return rotate_left(n);
    if (b > 1 && key > n->left->key) {
        n->left = rotate_left(n->left);
        return rotate_right(n);
    }
    if (b < -1 && key < n->right->key) {
        n->right = rotate_right(n->right);
        return rotate_left(n);
    }
    return n;
}

int avl_search_count(AVLNode* n, int target) {
    int c = 0;
    while (n) {
        c++;
        if (n->key == target) return c;
        else if (target < n->key) n = n->left;
        else n = n->right;
    }
    return c;
}

void avl_free(AVLNode* n) {
    if (!n) return;
    avl_free(n->left);
    avl_free(n->right);
    free(n);
}

void shuffle(int* a, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = a[i]; a[i] = a[j]; a[j] = t;
    }
}

void make1(int a[]) {
    int pool[MAXVAL + 1];
    for (int i = 0; i <= MAXVAL; i++) pool[i] = i;
    shuffle(pool, MAXVAL + 1);
    for (int i = 0; i < N; i++) a[i] = pool[i];
}
void make2(int a[]) { for (int i = 0; i < N; i++) a[i] = i; }
void make3(int a[]) { for (int i = 0; i < N; i++) a[i] = N - 1 - i; }
void make4(int a[]) { for (int i = 0; i < N; i++) a[i] = i * (i % 2 + 2); }

int arr_search(int a[], int t) {
    int c = 0;
    for (int i = 0; i < N; i++) {
        c++;
        if (a[i] == t) return c;
    }
    return c;
}

int main() {
    srand((unsigned)time(NULL));
    int data[N], q[N];
    for (int i = 0; i < N; i++) q[i] = rand() % (MAXVAL + 1);

    for (int d = 1; d <= 4; d++) {
        if (d == 1) make1(data);
        else if (d == 2) make2(data);
        else if (d == 3) make3(data);
        else make4(data);

        BSTNode* bst = NULL;
        AVLNode* avl = NULL;
        for (int i = 0; i < N; i++) {
            bst = bst_insert(bst, data[i]);
            avl = avl_insert(avl, data[i]);
        }

        long long ca = 0, cb = 0, cv = 0;
        for (int i = 0; i < N; i++) {
            int t = q[i];
            ca += arr_search(data, t);
            cb += bst_search_count(bst, t);
            cv += avl_search_count(avl, t);
        }

        printf("Array: µ¥ÀÌÅÍ (%d)¿¡¼­ Æò±Õ %.2fÈ¸ Å½»ö\n", d, (double)ca / N);
        printf("BST:   µ¥ÀÌÅÍ (%d)¿¡¼­ Æò±Õ %.2fÈ¸ Å½»ö\n", d, (double)cb / N);
        printf("AVL:   µ¥ÀÌÅÍ (%d)¿¡¼­ Æò±Õ %.2fÈ¸ Å½»ö\n\n", d, (double)cv / N);

        bst_free(bst);
        avl_free(avl);
    }
    return 0;
}
