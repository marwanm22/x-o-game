#include <iostream>

// 1. Define the Node structure for the BST
struct Node {
    int data;     // Key (value) stored in the node
    Node* left;   // Pointer to the left child
    Node* right;  // Pointer to the right child

    // Constructor to initialize a new node
    Node(int val) : data(val), left(nullptr), right(nullptr) {}
};

// 2. Define the Binary Search Tree (BST) ADT class
class BST {

public:

     Node* root; // Pointer to the root of the BST

    // Helper function for recursive insertion
    Node* insertRecursive(Node* current_node, int key) {
        // If the current node is null, we've found the insertion point
        if (current_node == nullptr) {
            return new Node(key);
        }

        // Traverse left or right based on the key
        if (key < current_node->data) {
            current_node->left = insertRecursive(current_node->left, key);
        } else if (key > current_node->data) {
            current_node->right = insertRecursive(current_node->right, key);
        }
        // If key == current_node->data, it's a duplicate (we'll ignore for simplicity
        // or handle as per specific requirements, e.g., allow in right subtree).
        // For this example, we assume unique keys or ignore duplicates.

        return current_node; // Return the (possibly updated) current node
    }

    // Helper function for recursive deletion (to free memory)
    void destroyTree(Node* current_node) {
        if (current_node != nullptr) {
            destroyTree(current_node->left);
            destroyTree(current_node->right);
            delete current_node;
        }
    }
















    // Constructor
    BST() : root(nullptr) {}

    // Destructor to clean up memory
    ~BST() {
        destroyTree(root);
    }

    // Public method to insert a key
    void insert(int key) {
        root = insertRecursive(root, key);
    }

    // Public method to perform in-order traversal (for verification)
    void inorderTraversal(Node* current_node) {
        if (current_node != nullptr) {
            inorderTraversal(current_node->left);
            std::cout << current_node->data << " ";
            inorderTraversal(current_node->right);
        }
    }

    // 3. Implementation of countNodes(ptr)
    // This function counts the total number of nodes in the BST rooted at 'ptr'.
    // If ptr is nullptr, it means an empty subtree, so the count is 0.
    // Otherwise, it's 1 (for the current node) plus the count of nodes in its left subtree
    // and the count of nodes in its right subtree.
    int countNodes(Node* ptr) {
        if (ptr == nullptr) {
            return 0; // Base case: an empty subtree has 0 nodes
        } else {
            // Recursive step: 1 (for the current node) + count from left subtree + count from right subtree
            return 1 + countNodes(ptr->left) + countNodes(ptr->right);
        }
    }

    // A public wrapper function to call countNodes on the root
    int getTotalNodes() {
        return countNodes(root);
    }
};

// Main function for testing the BST and countNodes
int main() {
    BST myBST;

    // Insert some elements into the BST
    myBST.insert(50);
    myBST.insert(30);
    myBST.insert(70);
    myBST.insert(20);
    myBST.insert(40);
    myBST.insert(60);
    myBST.insert(80);
    myBST.insert(10);
    myBST.insert(35);
    myBST.insert(75);

    std::cout << "Inorder Traversal of the BST: ";
    myBST.inorderTraversal(myBST.root); // Accessing root for traversal (usually a public method)
    std::cout << std::endl;

    // Use the countNodes function
    std::cout << "Total number of nodes in the BST: " << myBST.getTotalNodes() << std::endl; // Should be 10

    // Test with an empty tree
    BST emptyBST;
    std::cout << "Total number of nodes in an empty BST: " << emptyBST.getTotalNodes() << std::endl; // Should be 0

    // Example with a single node tree
    BST singleNodeBST;
    singleNodeBST.insert(100);
    std::cout << "Total number of nodes in a single-node BST: " << singleNodeBST.getTotalNodes() << std::endl; // Should be 1

    return 0;
}
