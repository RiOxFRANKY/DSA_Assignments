#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
} *Node;

Node createNode(int data) {
    Node node = (Node)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    return node;
}

Node insert(Node root, int data) {
    if (!root) return createNode(data);
    if (data < root->data)
        root->left = insert(root->left, data);
    else
        root->right = insert(root->right, data);
    return root;
}

void printDescending(Node root) {
    if (!root) return;
    printDescending(root->right);
    printf("%d ", root->data);
    printDescending(root->left);
}

int main() {
    Node root = NULL;
    int arr[] = {50, 30, 20, 40, 70, 60, 80};
    int n = sizeof(arr) / sizeof(arr[0]);

    for (int i = 0; i < n; i++)
        root = insert(root, arr[i]);

    printf("BST in descending order: ");
    printDescending(root);
    printf("\n");

    return 0;
}
