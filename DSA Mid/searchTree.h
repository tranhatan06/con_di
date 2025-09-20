#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept>
#include <queue> // For level-order traversal

using namespace std;

// Custom exception for BST operations
class BSTException : public runtime_error
{
public:
    explicit BSTException(const string &message) : runtime_error(message) {}
};

template <typename T>
struct CustomBinarySearchTree
{
    BinaryTreeNode<T> *rootNode = nullptr;

    // Private helper for adding a value (recursive)
    BinaryTreeNode<T> *insertValueRecursive(BinaryTreeNode<T> *node, T val)
    {
        if (node == nullptr)
        {
            return new BinaryTreeNode<T>(val);
        }
        if (val < node->value)
        {
            node->left = insertValueRecursive(node->left, val);
        }
        else if (val > node->value)
        {
            node->right = insertValueRecursive(node->right, val);
        }
        else
        {
            // Value already exists, throw an exception
            throw BSTException("Duplicate value not allowed in BST: " + to_string(val));
        }
        return node;
    }

    // Public method to add a single value
    void addValue(T val)
    {
        try
        {
            rootNode = insertValueRecursive(rootNode, val);
        }
        catch (const BSTException &e)
        {
            // Re-throw or handle as needed
            throw;
        }
    }

    // Public method to add multiple values from an array
    void addMultipleValues(const T *values, int size)
    {
        if (!values)
            throw invalid_argument("Input array for addMultipleValues is null");
        for (int i = 0; i < size; i++)
        {
            addValue(values[i]);
        }
    }

    // Private helper for searching a value (recursive)
    BinaryTreeNode<T> *findNodeRecursive(BinaryTreeNode<T> *node, T val) const
    {
        if (node == nullptr || node->value == val)
        {
            return node;
        }
        if (val < node->value)
        {
            return findNodeRecursive(node->left, val);
        }
        else
        {
            return findNodeRecursive(node->right, val);
        }
    }

    // Public method to search for a value (iterative version)
    BinaryTreeNode<T> *findNodeIterative(T val) const
    {
        BinaryTreeNode<T> *current = rootNode;
        while (current != nullptr)
        {
            if (val == current->value)
            {
                return current;
            }
            else if (val < current->value)
            {
                current = current->left;
            }
            else
            {
                current = current->right;
            }
        }
        return nullptr; // Value not found
    }

    // Private helper for clearing the tree (post-order traversal)
    void clearTreeRecursive(BinaryTreeNode<T> *node)
    {
        if (node == nullptr)
            return;
        clearTreeRecursive(node->left);
        clearTreeRecursive(node->right);
        delete node;
    }

    // Public method to clear the entire tree
    void clearTree()
    {
        clearTreeRecursive(rootNode);
        rootNode = nullptr;
    }

    // Check if a value exists in the tree
    bool containsValue(T val) const
    {
        return findNodeIterative(val) != nullptr;
    }

    // Private helper to find the minimum value node in a subtree
    BinaryTreeNode<T> *findMinNode(BinaryTreeNode<T> *node) const
    {
        BinaryTreeNode<T> *current = node;
        while (current && current->left != nullptr)
        {
            current = current->left;
        }
        return current;
    }

    // Private helper for removing a value (recursive)
    BinaryTreeNode<T> *removeValueRecursive(BinaryTreeNode<T> *node, T val)
    {
        if (node == nullptr)
        {
            throw BSTException("Value not found in BST for removal: " + to_string(val));
        }

        if (val < node->value)
        {
            node->left = removeValueRecursive(node->left, val);
        }
        else if (val > node->value)
        {
            node->right = removeValueRecursive(node->right, val);
        }
        else
        { // Node to be deleted found
            // Case 1: No child or one child
            if (node->left == nullptr)
            {
                BinaryTreeNode<T> *temp = node->right;
                delete node;
                return temp;
            }
            else if (node->right == nullptr)
            {
                BinaryTreeNode<T> *temp = node->left;
                delete node;
                return temp;
            }

            // Case 2: Two children
            // Find in-order successor (smallest in right subtree)
            BinaryTreeNode<T> *temp = findMinNode(node->right);
            node->value = temp->value;                                    // Copy successor's data to this node
            node->right = removeValueRecursive(node->right, temp->value); // Delete the successor
        }
        return node;
    }

    // Public method to remove a value
    void removeValue(T val)
    {
        try
        {
            rootNode = removeValueRecursive(rootNode, val);
        }
        catch (const BSTException &e)
        {
            // Re-throw or handle as needed
            throw;
        }
    }

    // In-order traversal (Left-Root-Right)
    void printInOrderTraversal(BinaryTreeNode<T> *node) const
    {
        if (node == nullptr)
            return;
        printInOrderTraversal(node->left);
        cout << node->value << " ";
        printInOrderTraversal(node->right);
    }

    // Pre-order traversal (Root-Left-Right)
    void printPreOrderTraversal(BinaryTreeNode<T> *node) const
    {
        if (node == nullptr)
            return;
        cout << node->value << " ";
        printPreOrderTraversal(node->left);
        printPreOrderTraversal(node->right);
    }

    // Post-order traversal (Left-Right-Root)
    void printPostOrderTraversal(BinaryTreeNode<T> *node) const
    {
        if (node == nullptr)
            return;
        printPostOrderTraversal(node->left);
        printPostOrderTraversal(node->right);
        cout << node->value << " ";
    }

    // Level-order traversal (Breadth-First Search)
    void printLevelOrderTraversal() const
    {
        if (rootNode == nullptr)
            return;
        queue<BinaryTreeNode<T> *> q;
        q.push(rootNode);

        while (!q.empty())
        {
            BinaryTreeNode<T> *current = q.front();
            q.pop();
            cout << current->value << " ";

            if (current->left != nullptr)
            {
                q.push(current->left);
            }
            if (current->right != nullptr)
            {
                q.push(current->right);
            }
        }
    }
};