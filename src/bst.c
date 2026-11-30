#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bst.h"

/* Allocates and initializes a new BST node */
BSTNode* createBSTNode(const Student *student) {
    if (student == NULL) return NULL;
    BSTNode *newNode = (BSTNode *)malloc(sizeof(BSTNode));
    if (newNode == NULL) {
        printf("[!] Error: Dynamic memory allocation failed for BST Node.\n");
        return NULL;
    }
    newNode->data = *student;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

/* Inserts a new student into the BST keyed by Student ID */
BSTNode* insertBST(BSTNode *root, const Student *student, int *success) {
    if (root == NULL) {
        if (success) *success = 1;
        return createBSTNode(student);
    }

    if (student->id < root->data.id) {
        root->left = insertBST(root->left, student, success);
    } else if (student->id > root->data.id) {
        root->right = insertBST(root->right, student, success);
    } else {
        /* Duplicate ID detected - BST keys must be strictly unique */
        if (success) *success = 0;
    }
    return root;
}

/* Searches for a student by ID in the BST while tracking comparison count */
BSTNode* searchBST(BSTNode *root, int id, int *comparisons) {
    if (comparisons == NULL) {
        int dummy = 0;
        comparisons = &dummy;
    }

    BSTNode *curr = root;
    while (curr != NULL) {
        (*comparisons)++;
        if (id == curr->data.id) {
            return curr; /* Found */
        } else if (id < curr->data.id) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return NULL; /* Not found */
}

/* Finds the node with minimum ID in a given subtree (inorder successor candidate) */
BSTNode* findMinNode(BSTNode *node) {
    BSTNode *curr = node;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

/* Finds the node with maximum ID in a given subtree */
BSTNode* findMaxNode(BSTNode *node) {
    BSTNode *curr = node;
    while (curr != NULL && curr->right != NULL) {
        curr = curr->right;
    }
    return curr;
}

/* Deletes a student node by ID from BST handling 0, 1, and 2 children cases */
BSTNode* deleteBST(BSTNode *root, int id, int *success) {
    if (root == NULL) {
        if (success) *success = 0;
        return NULL;
    }

    if (id < root->data.id) {
        root->left = deleteBST(root->left, id, success);
    } else if (id > root->data.id) {
        root->right = deleteBST(root->right, id, success);
    } else {
        /* Node with matching ID found */
        if (success) *success = 1;

        /* Case 1: Node with only one child or no child */
        if (root->left == NULL) {
            BSTNode *temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            BSTNode *temp = root->left;
            free(root);
            return temp;
        }

        /* Case 2: Node with two children */
        /* Get inorder successor (smallest in the right subtree) */
        BSTNode *temp = findMinNode(root->right);

        /* Copy the inorder successor's content to this node */
        root->data = temp->data;

        /* Delete the inorder successor */
        int dummySuccess = 0;
        root->right = deleteBST(root->right, temp->data.id, &dummySuccess);
    }
    return root;
}

/* Inorder Traversal (Left, Root, Right) - produces sorted order by Student ID */
void inorderTraversal(const BSTNode *root) {
    if (root == NULL) return;
    inorderTraversal(root->left);
    printStudentRow(&(root->data));
    inorderTraversal(root->right);
}

/* Preorder Traversal (Root, Left, Right) */
void preorderTraversal(const BSTNode *root) {
    if (root == NULL) return;
    printf("  [ID: %-4d | Name: %-18.18s | Branch: %-8.8s | Total: %5.1f/%.0f | Pct: %6.2f%% | Grd: %-2s]\n",
           root->data.id, root->data.name, root->data.course,
           root->data.totalMarks, MAX_TOTAL_MARKS, root->data.percentage, root->data.grade);
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

/* Postorder Traversal (Left, Right, Root) */
void postorderTraversal(const BSTNode *root) {
    if (root == NULL) return;
    postorderTraversal(root->left);
    postorderTraversal(root->right);
    printf("  [ID: %-4d | Name: %-18.18s | Branch: %-8.8s | Total: %5.1f/%.0f | Pct: %6.2f%% | Grd: %-2s]\n",
           root->data.id, root->data.name, root->data.course,
           root->data.totalMarks, MAX_TOTAL_MARKS, root->data.percentage, root->data.grade);
}

/* Calculates the height of the BST */
int getTreeHeight(const BSTNode *root) {
    if (root == NULL) return 0;
    int leftHeight = getTreeHeight(root->left);
    int rightHeight = getTreeHeight(root->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

/* Calculates total number of nodes in the BST */
int getTreeNodeCount(const BSTNode *root) {
    if (root == NULL) return 0;
    return 1 + getTreeNodeCount(root->left) + getTreeNodeCount(root->right);
}

/* Displays the 2D tree structure graphically in the console */
void displayTreeStructure(const BSTNode *root, int space) {
    const int COUNT = 8;
    if (root == NULL) return;

    /* Increase distance between levels */
    space += COUNT;

    /* Process right child first (displayed at the top) */
    displayTreeStructure(root->right, space);

    /* Print current node after space count */
    printf("\n");
    for (int i = COUNT; i < space; i++) {
        printf(" ");
    }
    printf("+---( ID: %d | %s )\n", root->data.id, root->data.name);

    /* Process left child (displayed at the bottom) */
    displayTreeStructure(root->left, space);
}

/* Recursively deallocates all BST nodes to prevent memory leaks */
void freeBST(BSTNode *root) {
    if (root == NULL) return;
    freeBST(root->left);
    freeBST(root->right);
    free(root);
}
