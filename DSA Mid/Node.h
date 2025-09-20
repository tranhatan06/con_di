#pragma once
#include <iostream>

// For custom singly linked list
template <typename T>
struct SinglyLinkedNode
{
    T data;
    SinglyLinkedNode<T> *next;

    SinglyLinkedNode() : data(T()), next(nullptr) {}
    SinglyLinkedNode(const T &value) : data(value), next(nullptr) {}
    SinglyLinkedNode(const T &value, SinglyLinkedNode<T> *nextNode) : data(value), next(nextNode) {}
};

// For custom doubly linked list
template <typename T>
struct DoublyLinkedNode
{
    T data;
    DoublyLinkedNode<T> *prev;
    DoublyLinkedNode<T> *next;

    DoublyLinkedNode(const T &value) : data(value), prev(nullptr), next(nullptr) {}
    DoublyLinkedNode(const T &value, DoublyLinkedNode<T> *prevNode, DoublyLinkedNode<T> *nextNode)
        : data(value), prev(prevNode), next(nextNode) {}
};

// For custom binary search tree
template <typename T>
struct BinaryTreeNode
{
    T value;
    BinaryTreeNode<T> *left;
    BinaryTreeNode<T> *right;

    BinaryTreeNode() : value(T()), left(nullptr), right(nullptr) {}
    BinaryTreeNode(const T &val) : value(val), left(nullptr), right(nullptr) {}
};