#include <stdio.h>
#include <stdlib.h>

// Structure for a Binary Tree Node
struct Node {
    int key;
    struct Node* left;
    struct Node* right;
};

// Queue node structure for Level-Order Insertion
struct QueueNode {
    struct Node* treeNode;
    struct QueueNode* next;
};

// Queue front and rear pointers
struct QueueNode *front = NULL, *rear = NULL;

// Function to create a new tree node
struct Node* createNode(int key) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Memory error\n");
        return NULL;
    }
    newNode->key = key;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// Queue functions for tracking insertion positions
void enqueue(struct Node* treeNode) {
    struct QueueNode* temp = (struct QueueNode*)malloc(sizeof(struct QueueNode));
    temp->treeNode = treeNode;
    temp->next = NULL;
    if (rear == NULL) {
        front = rear = temp;
        return;
    }
    rear->next = temp;
    rear = temp;
}

struct Node* dequeue() {
    if (front == NULL) return NULL;
    struct QueueNode* temp = front;
    struct Node* treeNode = temp->treeNode;
    front = front->next;
    if (front == NULL) rear = NULL;
    free(temp);
    return treeNode;
}

// i. createTree() - Inserts elements into the binary tree in level order
struct Node* createTree(struct Node* root, int key) {
    struct Node* newNode = createNode(key);

    // If the tree is empty, the new node becomes the root
    if (root == NULL) {
        root = newNode;
        return root;
    }

    // Initialize level-order traversal queue
    front = rear = NULL;
    enqueue(root);

    while (front != NULL) {
        struct Node* temp = dequeue();

        // Check left child
        if (temp->left == NULL) {
            temp->left = newNode;
            break;
        } else {
            enqueue(temp->left);
        }

        // Check right child
        if (temp->right == NULL) {
            temp->right = newNode;
            break;
        } else {
            enqueue(temp->right);
        }
    }
    return root;
}

// ii. preorder() - Preorder Traversal (Root, Left, Right)
void preorder(struct Node* root) {
    if (root != NULL) {
        printf("%d ", root->key);
        preorder(root->left);
        preorder(root->right);
    }
}

// iii. inorder() - Inorder Traversal (Left, Root, Right)
void inorder(struct Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("%d ", root->key);
        inorder(root->right);
    }
}

// iv. postorder() - Postorder Traversal (Left, Right, Root)
void postorder(struct Node* root) {
    if (root != NULL) {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->key);
    }
}

// Main function providing the Menu-Driven Interface
int main() {
    struct Node* root = NULL;
    int choice, key, n, i;

    while (1) {
        printf("\n--- BINARY TREE MENU ---");
        printf("\n1. Create Binary Tree (Insert Element)");
        printf("\n2. Display Preorder Traversal");
        printf("\n3. Display Inorder Traversal");
        printf("\n4. Display Postorder Traversal");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter number of elements to insert: ");
                scanf("%d", &n);
                printf("Enter %d integer elements: ", n);
                for (i = 0; i < n; i++) {
                    scanf("%d", &key);
                    root = createTree(root, key);
                }
                printf("Elements inserted successfully.\n");
                break;

            case 2:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("Preorder Traversal: ");
                    preorder(root);
                    printf("\n");
                }
                break;

            case 3:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("Inorder Traversal: ");
                    inorder(root);
                    printf("\n");
                }
                break;

            case 4:
                if (root == NULL) {
                    printf("Tree is empty.\n");
                } else {
                    printf("Postorder Traversal: ");
                    postorder(root);
                    printf("\n");
                }
                break;

            case 5:
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid choice! Please select an option between 1 and 5.\n");
        }
    }
