#ifndef BST_H
#define BST_H

#include "student.h"

/* Structure representing a Node in the Binary Search Tree */
typedef struct BSTNode {
    Student data;                   /* Student record payload */
    struct BSTNode *left;           /* Pointer to left child */
    struct BSTNode *right;          /* Pointer to right child */
} BSTNode;

/* BST Function Prototypes */
BSTNode* createBSTNode(const Student *student);
BSTNode* insertBST(BSTNode *root, const Student *student, int *success);
BSTNode* searchBST(BSTNode *root, int id, int *comparisons);
BSTNode* deleteBST(BSTNode *root, int id, int *success);
BSTNode* findMinNode(BSTNode *node);
BSTNode* findMaxNode(BSTNode *node);

/* Tree Traversals */
void inorderTraversal(const BSTNode *root);
void preorderTraversal(const BSTNode *root);
void postorderTraversal(const BSTNode *root);

/* Tree Visualization & Diagnostics */
void displayTreeStructure(const BSTNode *root, int space);
int getTreeHeight(const BSTNode *root);
int getTreeNodeCount(const BSTNode *root);

/* Memory Management */
void freeBST(BSTNode *root);

#endif /* BST_H */
