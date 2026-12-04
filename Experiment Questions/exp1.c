/*
 * Experiment 1: Iterative and Recursive Binary Search Tree
 * Question: Write a C program to implement iterative and recursive Binary Search
 *           Tree (BST) insertion and search operations, and compare their performance.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now_ms(void) {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}

typedef struct Node {
    int key;
    struct Node *left, *right;
} Node;

Node* create_node(int key) {
    Node* n = (Node*)malloc(sizeof(Node));
    n->key = key;
    n->left = n->right = NULL;
    return n;
}

/* ---------------- RECURSIVE OPERATIONS ---------------- */
Node* insert_recursive(Node* root, int key) {
    if (root == NULL) return create_node(key);
    if (key < root->key)
        root->left = insert_recursive(root->left, key);
    else if (key > root->key)
        root->right = insert_recursive(root->right, key);
    return root;
}

Node* search_recursive(Node* root, int key) {
    if (root == NULL || root->key == key) return root;
    if (key < root->key) return search_recursive(root->left, key);
    return search_recursive(root->right, key);
}

/* ---------------- ITERATIVE OPERATIONS ---------------- */
Node* insert_iterative(Node* root, int key) {
    Node* new_node = create_node(key);
    if (root == NULL) return new_node;
    Node *curr = root, *parent = NULL;
    while (curr != NULL) {
        parent = curr;
        if (key < curr->key) curr = curr->left;
        else if (key > curr->key) curr = curr->right;
        else { free(new_node); return root; }
    }
    if (key < parent->key) parent->left = new_node;
    else parent->right = new_node;
    return root;
}

Node* search_iterative(Node* root, int key) {
    Node* curr = root;
    while (curr != NULL) {
        if (key == curr->key) return curr;
        curr = (key < curr->key) ? curr->left : curr->right;
    }
    return NULL;
}

void free_tree(Node* root) {
    if (!root) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

/* ---------------- PERFORMANCE COMPARISON ---------------- */
int main(void) {
    int sizes[] = {1000, 5000, 10000, 25000, 50000};
    srand(42);
    volatile int found = 0;

    printf("%-12s | %-22s | %-22s\n",
           "Nodes (N)", "Iterative Time (ms)", "Recursive Time (ms)");
    printf("--------------------------------------------------------------\n");

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        int *data = (int*)malloc(n * sizeof(int));
        for (int i = 0; i < n; i++) data[i] = rand() % (n * 10);

        Node *bst_iter = NULL, *bst_rec = NULL;

        double t0 = now_ms();
        for (int i = 0; i < n; i++) bst_iter = insert_iterative(bst_iter, data[i]);
        for (int i = 0; i < 2000; i++) if (search_iterative(bst_iter, data[i % n])) found++;
        double time_iter = now_ms() - t0;

        double t1 = now_ms();
        for (int i = 0; i < n; i++) bst_rec = insert_recursive(bst_rec, data[i]);
        for (int i = 0; i < 2000; i++) if (search_recursive(bst_rec, data[i % n])) found++;
        double time_rec = now_ms() - t1;

        printf("%-12d | %-22.4f | %-22.4f\n", n, time_iter, time_rec);
        free_tree(bst_iter);
        free_tree(bst_rec);
        free(data);
    }
    return 0;
}