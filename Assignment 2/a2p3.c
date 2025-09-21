#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int val;
    struct Node* left;
    struct Node* right;
} *TreeNode;

typedef struct BT{
    TreeNode root;
} *BinaryTree;

BinaryTree createTree() {
    BinaryTree tree = (BinaryTree)malloc(sizeof(struct BT));
    tree->root = NULL;
    return tree;
}

TreeNode createNode(int val) {
    TreeNode newNode = (TreeNode)malloc(sizeof(struct Node));
    newNode->val = val;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

BinaryTree BuildTree(int preorder[], int inorder[], int size) {
    if (size == 0) return NULL;
    
    BinaryTree tree = createTree();
    tree->root = createNode(preorder[0]);
    
    if (size == 1) return tree;
    
    int rootIndex = 0;
    for (int i = 0; i < size; i++) {
        if (inorder[i] == preorder[0]) {
            rootIndex = i;
            break;
        }
    }
    
    int leftSize = rootIndex;
    int rightSize = size - rootIndex - 1;
    
    if (leftSize > 0) {
        BinaryTree leftSubtree = BuildTree(preorder + 1, inorder, leftSize);
        tree->root->left = leftSubtree->root;
        free(leftSubtree);
    }
    
    if (rightSize > 0) {
        BinaryTree rightSubtree = BuildTree(preorder + 1 + leftSize, inorder + rootIndex + 1, rightSize);
        tree->root->right = rightSubtree->root;
        free(rightSubtree);
    }
    
    return tree;
}


int main() {
    
    return 0;
}