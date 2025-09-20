#pragma once
#include "Node.h"
#include <iostream>
#include <stdexcept> // For out_of_range

using namespace std;

template <typename T>
struct CustomSinglyLinkedList
{
	SinglyLinkedNode<T> *headPtr = nullptr;
	SinglyLinkedNode<T> *tailPtr = nullptr;
	int currentSize = 0; // Added to track size efficiently

	// Retrieve value at a specific index
	T retrieveValueAtIndex(int index)
	{
		if (index < 0 || index >= currentSize)
		{
			throw out_of_range("retrieveValueAtIndex(): Index out of bounds.");
		}
		SinglyLinkedNode<T> *currentNode = headPtr;
		for (int i = 0; i < index; i++)
		{
			currentNode = currentNode->next;
		}
		return currentNode->data;
	}

	// Add a node to the end of the list
	void append(const T &val)
	{
		SinglyLinkedNode<T> *newNode = new SinglyLinkedNode<T>(val);
		if (!headPtr)
		{
			headPtr = tailPtr = newNode;
		}
		else
		{
			tailPtr->next = newNode;
			tailPtr = newNode;
		}
		currentSize++;
	}

	// Insert a node at a specific index
	void insertAtPosition(const T &val, int index)
	{
		if (index < 0 || index > currentSize)
		{
			throw out_of_range("insertAtPosition(): Index out of bounds.");
		}
		if (index == 0)
		{
			prepend(val);
			return;
		}
		if (index == currentSize)
		{
			append(val);
			return;
		}

		SinglyLinkedNode<T> *current = headPtr;
		for (int i = 0; i < index - 1; i++)
		{
			current = current->next;
		}
		SinglyLinkedNode<T> *newNode = new SinglyLinkedNode<T>(val, current->next);
		current->next = newNode;
		currentSize++;
	}

	// Print all elements in the list
	void displayList()
	{
		SinglyLinkedNode<T> *currentNode = headPtr;
		while (currentNode)
		{
			cout << currentNode->data << " -> ";
			currentNode = currentNode->next;
		}
		cout << "nullptr\n";
	}

	// --- Homework functions (re-implemented/renamed) ---

	int getCurrentSize() const
	{
		return currentSize;
	}

	void removeAtPosition(int index)
	{
		if (index < 0 || index >= currentSize)
		{
			throw out_of_range("removeAtPosition(): Index out of bounds.");
		}
		if (!headPtr)
			return;

		if (index == 0)
		{
			SinglyLinkedNode<T> *temp = headPtr;
			headPtr = headPtr->next;
			if (!headPtr)
				tailPtr = nullptr; // List became empty
			delete temp;
		}
		else
		{
			SinglyLinkedNode<T> *current = headPtr;
			for (int i = 0; i < index - 1; i++)
			{
				current = current->next;
			}
			SinglyLinkedNode<T> *temp = current->next;
			current->next = temp->next;
			if (temp == tailPtr)
				tailPtr = current; // Removed tail
			delete temp;
		}
		currentSize--;
	}

	void removeAllOccurrences(const T &val)
	{
		// Remove from head
		while (headPtr && headPtr->data == val)
		{
			SinglyLinkedNode<T> *temp = headPtr;
			headPtr = headPtr->next;
			delete temp;
			currentSize--;
		}
		if (!headPtr)
		{ // List became empty
			tailPtr = nullptr;
			return;
		}

		SinglyLinkedNode<T> *current = headPtr;
		while (current && current->next)
		{
			if (current->next->data == val)
			{
				SinglyLinkedNode<T> *temp = current->next;
				current->next = temp->next;
				if (temp == tailPtr)
					tailPtr = current; // Removed tail
				delete temp;
				currentSize--;
			}
			else
			{
				current = current->next;
			}
		}
	}

	void addRange(const T *values, int count)
	{
		if (!values || count <= 0)
			return;
		for (int i = 0; i < count; i++)
		{
			append(values[i]);
		}
	}

	void clearList()
	{
		SinglyLinkedNode<T> *current = headPtr;
		while (current)
		{
			SinglyLinkedNode<T> *temp = current;
			current = current->next;
			delete temp;
		}
		headPtr = tailPtr = nullptr;
		currentSize = 0;
	}

	SinglyLinkedNode<T> *getNodeReference(int index)
	{
		if (index < 0 || index >= currentSize)
		{
			throw out_of_range("getNodeReference(): Index out of bounds.");
		}
		SinglyLinkedNode<T> *current = headPtr;
		for (int i = 0; i < index; i++)
		{
			current = current->next;
		}
		return current;
	}

	void insertAfterNode(const T &val, SinglyLinkedNode<T> *targetNode)
	{
		if (!targetNode)
		{
			throw invalid_argument("insertAfterNode(): Target node cannot be null.");
		}
		SinglyLinkedNode<T> *newNode = new SinglyLinkedNode<T>(val, targetNode->next);
		targetNode->next = newNode;
		if (newNode->next == nullptr)
			tailPtr = newNode; // New node is the new tail
		currentSize++;
	}

	void removeSpecificNode(SinglyLinkedNode<T> *targetNode)
	{
		if (!headPtr || !targetNode)
			return;

		if (targetNode == headPtr)
		{
			headPtr = headPtr->next;
			if (tailPtr == targetNode)
				tailPtr = headPtr; // If it was the only node
			delete targetNode;
			currentSize--;
			return;
		}

		SinglyLinkedNode<T> *current = headPtr;
		while (current && current->next != targetNode)
		{
			current = current->next;
		}

		if (current && current->next == targetNode)
		{
			current->next = targetNode->next;
			if (targetNode == tailPtr)
				tailPtr = current; // Removed tail
			delete targetNode;
			currentSize--;
		}
	}

	void prepend(const T &val)
	{
		SinglyLinkedNode<T> *newNode = new SinglyLinkedNode<T>(val, headPtr);
		headPtr = newNode;
		if (!tailPtr)
			tailPtr = headPtr; // If list was empty
		currentSize++;
	}

	void appendToTail(const T &val)
	{				 // Renamed from insertTail to appendToTail for clarity
		append(val); // Re-use existing append logic
	}

	// New utility function: Check if list contains a value
	bool contains(const T &val) const
	{
		SinglyLinkedNode<T> *current = headPtr;
		while (current)
		{
			if (current->data == val)
				return true;
			current = current->next;
		}
		return false;
	}
};

template <typename T>
struct CustomDoublyLinkedList
{
	DoublyLinkedNode<T> *headPtr = nullptr;
	DoublyLinkedNode<T> *tailPtr = nullptr;
	int currentSize = 0; // Added to track size efficiently

	// Check if the list is empty
	bool isListEmpty() const
	{
		return headPtr == nullptr;
	}

	int getCurrentSize() const
	{
		return currentSize;
	}

	// Retrieve value at a specific index
	T retrieveValueAtIndex(int index)
	{
		if (index < 0 || index >= currentSize)
		{
			throw out_of_range("retrieveValueAtIndex(): Index out of bounds.");
		}
		DoublyLinkedNode<T> *current = headPtr;
		for (int i = 0; i < index; i++)
		{
			current = current->next;
		}
		return current->data;
	}

	// Insert a node at the beginning
	void prepend(const T &value)
	{
		DoublyLinkedNode<T> *newNode = new DoublyLinkedNode<T>(value);
		if (!headPtr)
		{ // List is empty
			headPtr = tailPtr = newNode;
		}
		else
		{
			newNode->next = headPtr;
			headPtr->prev = newNode;
			headPtr = newNode;
		}
		currentSize++;
	}

	// Add a node to the end
	void append(const T &value)
	{
		DoublyLinkedNode<T> *newNode = new DoublyLinkedNode<T>(value);
		if (!headPtr)
		{
			headPtr = tailPtr = newNode;
		}
		else
		{
			tailPtr->next = newNode;
			newNode->prev = tailPtr;
			tailPtr = newNode;
		}
		currentSize++;
	}

	// Insert a node at a specific index
	void insertAtPosition(const T &value, int index)
	{
		if (index < 0 || index > currentSize)
		{
			throw out_of_range("insertAtPosition(): Index out of bounds.");
		}
		if (index == 0)
		{
			prepend(value);
			return;
		}
		if (index == currentSize)
		{
			append(value);
			return;
		}

		DoublyLinkedNode<T> *current = headPtr;
		for (int i = 0; i < index; i++)
		{ // Iterate to the node at 'index'
			current = current->next;
		}
		DoublyLinkedNode<T> *newNode = new DoublyLinkedNode<T>(value, current->prev, current);
		current->prev->next = newNode;
		current->prev = newNode;
		currentSize++;
	}

	// Remove node at a specific index
	void removeAtPosition(int index)
	{
		if (index < 0 || index >= currentSize)
		{
			throw out_of_range("removeAtPosition(): Index out of bounds.");
		}
		if (!headPtr)
			return;

		DoublyLinkedNode<T> *nodeToRemove;
		if (index == 0)
		{
			nodeToRemove = headPtr;
			headPtr = headPtr->next;
			if (headPtr)
				headPtr->prev = nullptr;
			else
				tailPtr = nullptr; // List became empty
		}
		else if (index == currentSize - 1)
		{
			nodeToRemove = tailPtr;
			tailPtr = tailPtr->prev;
			if (tailPtr)
				tailPtr->next = nullptr;
			else
				headPtr = nullptr; // List became empty
		}
		else
		{
			nodeToRemove = headPtr;
			for (int i = 0; i < index; i++)
			{
				nodeToRemove = nodeToRemove->next;
			}
			nodeToRemove->prev->next = nodeToRemove->next;
			nodeToRemove->next->prev = nodeToRemove->prev;
		}
		delete nodeToRemove;
		currentSize--;
	}

	// Remove all occurrences of a specific value
	void removeAllOccurrences(const T &value)
	{
		DoublyLinkedNode<T> *current = headPtr;
		while (current)
		{
			if (current->data == value)
			{
				DoublyLinkedNode<T> *nodeToDelete = current;
				current = current->next; // Move to next before deleting

				if (nodeToDelete == headPtr)
				{
					headPtr = nodeToDelete->next;
					if (headPtr)
						headPtr->prev = nullptr;
				}
				else if (nodeToDelete == tailPtr)
				{
					tailPtr = nodeToDelete->prev;
					if (tailPtr)
						tailPtr->next = nullptr;
				}
				else
				{
					nodeToDelete->prev->next = nodeToDelete->next;
					nodeToDelete->next->prev = nodeToDelete->prev;
				}
				delete nodeToDelete;
				currentSize--;
			}
			else
			{
				current = current->next;
			}
		}
		if (currentSize == 0)
		{ // Ensure head/tail are null if list is empty
			headPtr = tailPtr = nullptr;
		}
	}

	// Remove a specific node reference
	void removeSpecificNode(DoublyLinkedNode<T> *nodeToRemove)
	{
		if (!nodeToRemove || !headPtr)
			return;

		if (nodeToRemove == headPtr)
		{
			headPtr = nodeToRemove->next;
			if (headPtr)
				headPtr->prev = nullptr;
			else
				tailPtr = nullptr; // List became empty
		}
		else if (nodeToRemove == tailPtr)
		{
			tailPtr = nodeToRemove->prev;
			if (tailPtr)
				tailPtr->next = nullptr;
			else
				headPtr = nullptr; // List became empty
		}
		else
		{
			nodeToRemove->prev->next = nodeToRemove->next;
			nodeToRemove->next->prev = nodeToRemove->prev;
		}
		delete nodeToRemove;
		currentSize--;
	}

	// Add a range of values
	void addRange(const T *values, int count)
	{
		if (!values || count <= 0)
			return;
		for (int i = 0; i < count; i++)
		{
			append(values[i]);
		}
	}

	// Clear all nodes from the list
	void clearList()
	{
		DoublyLinkedNode<T> *current = headPtr;
		while (current)
		{
			DoublyLinkedNode<T> *temp = current;
			current = current->next;
			delete temp;
		}
		headPtr = tailPtr = nullptr;
		currentSize = 0;
	}

	// Get node reference at index
	DoublyLinkedNode<T> *getNodeReference(int index)
	{
		if (index < 0 || index >= currentSize)
		{
			throw out_of_range("getNodeReference(): Index out of bounds.");
		}
		DoublyLinkedNode<T> *current = headPtr;
		for (int i = 0; i < index; i++)
		{
			current = current->next;
		}
		return current;
	}

	// Insert after a specific node
	void insertAfterNode(const T &value, DoublyLinkedNode<T> *targetNode)
	{
		if (!targetNode)
		{
			throw invalid_argument("insertAfterNode(): Target node cannot be null.");
		}
		DoublyLinkedNode<T> *newNode = new DoublyLinkedNode<T>(value, targetNode, targetNode->next);
		targetNode->next = newNode;
		if (newNode->next)
			newNode->next->prev = newNode;
		else
			tailPtr = newNode; // New node is the new tail
		currentSize++;
	}

	// Insert before a specific node
	void insertBeforeNode(const T &value, DoublyLinkedNode<T> *targetNode)
	{
		if (!targetNode)
		{
			throw invalid_argument("insertBeforeNode(): Target node cannot be null.");
		}
		DoublyLinkedNode<T> *newNode = new DoublyLinkedNode<T>(value, targetNode->prev, targetNode);
		targetNode->prev = newNode;
		if (newNode->prev)
			newNode->prev->next = newNode;
		else
			headPtr = newNode; // New node is the new head
		currentSize++;
	}

	void displayList()
	{
		DoublyLinkedNode<T> *current = headPtr;
		while (current)
		{
			cout << current->data << " <-> ";
			current = current->next;
		}
		cout << "nullptr\n";
	}

	// New utility function: Reverse the list
	void reverseList()
	{
		DoublyLinkedNode<T> *current = headPtr;
		DoublyLinkedNode<T> *temp = nullptr;

		while (current)
		{
			temp = current->prev;
			current->prev = current->next;
			current->next = temp;
			current = current->prev; // Move to the next node in the original list
		}

		// Swap head and tail
		temp = headPtr;
		headPtr = tailPtr;
		tailPtr = temp;
	}
};