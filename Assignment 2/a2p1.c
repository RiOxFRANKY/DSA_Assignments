#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int val;
    struct Node* left;
    struct Node* right;
} *TreeNode;

typedef struct {
    TreeNode root;
} *BinaryTree;

typedef struct q{
    TreeNode arr[100];
    int front, rear;
} *Queue;

Queue createQueue() {
    Queue q = (Queue)malloc(sizeof(struct q));
    q->front = -1;
    q->rear = -1;
    return q;
}

int isEmpty(Queue q) {
    return q->front == -1;
}

void enqueue(Queue q, TreeNode node) {
    if (q->rear == 99) return;
    
    if (q->front == -1) q->front = 0;

    q->arr[++q->rear] = node;
}

TreeNode dequeue(Queue q) {
    if (isEmpty(q)) return NULL;
    
    TreeNode node = q->arr[q->front];
    if (q->front == q->rear) {
        q->front = -1;
        q->rear = -1;
    } else {
        q->front++;
    }
    return node;
}

TreeNode createTreeNode(int val) {
    TreeNode newNode = (TreeNode)malloc(sizeof(struct Node));
    newNode->val = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BinaryTree createBinaryTree() {
    BinaryTree tree = (BinaryTree)malloc(sizeof(struct {
        TreeNode root;
    }));
    tree->root = NULL;
    return tree;
}

BinaryTree insert(BinaryTree tree, int val) {
    TreeNode newNode = createTreeNode(val);
    if (tree->root == NULL) {
        tree->root = newNode;
        return tree;
    }
    
    Queue q = createQueue();
    enqueue(q, tree->root);
    
    while (!isEmpty(q)) {
        TreeNode node = dequeue(q);
        
        if (node->left == NULL) {
            node->left = newNode;
            break;
        } else {
            enqueue(q, node->left);
        }
        
        if (node->right == NULL) {
            node->right = newNode;
            break;
        } else {
            enqueue(q, node->right);
        }
    }
    
    free(q);
    return tree;
}

void inorder(TreeNode node){
    if (node == NULL) return;
    inorder(node->left);
    printf("%d ", node->val);
    inorder(node->right);
    return;
}

void preorder(TreeNode node){
    if (node == NULL) return;
    printf("%d ", node->val);
    preorder(node->left);
    preorder(node->right);
    return;
}

void postorder(TreeNode node){
    if (node == NULL) return;
    postorder(node->left);
    postorder(node->right);
    printf("%d ", node->val);
    return;
}

void freeNodes(TreeNode node){
    if (node != NULL) {
        freeNodes(node->left);
        freeNodes(node->right);
        free(node);
    };
}


BinaryTree deleteTree(BinaryTree tree) {
    if (tree == NULL) return NULL;
    
    freeNodes(tree->root);
    free(tree);
    return NULL;
}



int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "r");
    if (f == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }
    
    int n;
    fscanf(f, "%d", &n);
    BinaryTree tree = createBinaryTree();
    for (int i = 0; i < n; i++) {
        int val;
        fscanf(f, "%d", &val);
        tree = insert(tree, val);
    }
    fclose(f);
    printf("Inorder: ");
    inorder(tree->root);
    printf("\nPreorder: ");
    preorder(tree->root);
    printf("\nPostorder: ");
    postorder(tree->root);
    printf("\n");
    tree = deleteTree(tree);
    return 0;
}