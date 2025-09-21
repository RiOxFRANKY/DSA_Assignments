#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
} *Node;

Node createNode(int data, Node parent) {
    Node node = (Node)malloc(sizeof(struct Node));
    node->data = data;
    node->left = node->right = NULL;
    node->parent = parent;
    return node;
}

void swap(Node a, Node b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

Node insert(Node root, int data) {
    Node new_node = createNode(data, NULL);
    if (!root) return new_node;

    Node queue[1000];
    int front = 0, rear = 0;
    queue[rear++] = root;

    while (front < rear) {
        Node temp = queue[front++];
        if (!temp->left) {
            temp->left = new_node;
            new_node->parent = temp;
            break;
        } else {
            queue[rear++] = temp->left;
        }

        if (!temp->right) {
            temp->right = new_node;
            new_node->parent = temp;
            break;
        } else {
            queue[rear++] = temp->right;
        }
    }

    Node current = new_node;
    while (current->parent && current->data > current->parent->data) {
        swap(current, current->parent);
        current = current->parent;
    }

    return root;
}

Node findLastNode(Node root) {
    if (!root) return NULL;
    Node queue[1000];
    int front = 0, rear = 0;
    queue[rear++] = root;
    Node last = NULL;

    while (front < rear) {
        last = queue[front++];
        if (last->left) queue[rear++] = last->left;
        if (last->right) queue[rear++] = last->right;
    }
    return last;
}

Node deleteRoot(Node root) {
    if (!root) return NULL;
    Node last = findLastNode(root);
    if (!last) return NULL;

    if (last == root) {
        free(root);
        return NULL;
    }

    root->data = last->data;

    if (last->parent->left == last)
        last->parent->left = NULL;
    else
        last->parent->right = NULL;

    free(last);

    Node current = root;
    while (1) {
        Node largest = current;
        if (current->left && current->left->data > largest->data)
            largest = current->left;
        if (current->right && current->right->data > largest->data)
            largest = current->right;

        if (largest == current)
            break;

        swap(current, largest);
        current = largest;
    }

    return root;
}

void inorder(Node root) {
    if (!root) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main() {
    Node root = NULL;
    int arr[] = {10, 20, 5, 6, 1, 8, 9};
    int n = sizeof(arr)/sizeof(arr[0]);
    for (int i = 0; i < n; i++)
        root = insert(root, arr[i]);

    inorder(root);
    printf("\n");

    root = deleteRoot(root);
    inorder(root);
    printf("\n");

    return 0;
}
