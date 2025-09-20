#include <iostream>
#include <string>
#include <cstdlib>   // For system() if needed, but we'll replace it
#include <stdexcept> // For general exceptions

// Include our custom data structures
#include "searchTree.h"
#include "linkedList.h"
#include "hashTable.h"
#include "binarysearch.h" // Our custom binary search

#ifdef _WIN32
#include <windows.h> // For Windows-specific console functions
#endif

using namespace std;

// Global string for pausing console output
string consolePauseBuffer;

// Function to clear the console screen (more portable than system("cls"))
void clearConsoleScreen()
{
#ifdef _WIN32
    // Windows-specific clear screen
    COORD topLeft = {0, 0};
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO screen;
    DWORD written;

    GetConsoleScreenBufferInfo(console, &screen);
    FillConsoleOutputCharacterA(console, ' ', screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
    FillConsoleOutputAttribute(console, FOREGROUND_GREEN | FOREGROUND_RED | FOREGROUND_BLUE, screen.dwSize.X * screen.dwSize.Y, topLeft, &written);
    SetConsoleCursorPosition(console, topLeft);
#else
    // ANSI escape code for clearing screen (works on most Unix-like terminals)
    cout << "\033[2J\033[1;1H";
#endif
}

void runBinarySearchTreeTests()
{
    cout << "=== Executing Custom Binary Search Tree Tests ===" << endl;
    CustomBinarySearchTree<int> myTree;

    try
    {
        cout << "Adding values: 10, 5, 15, 12, 20...\n";
        myTree.addValue(10);
        myTree.addValue(5);
        myTree.addValue(15);
        myTree.addValue(12);
        myTree.addValue(20);

        cout << "In-order traversal: ";
        myTree.printInOrderTraversal(myTree.rootNode);
        cout << endl;

        cout << "Pre-order traversal: ";
        myTree.printPreOrderTraversal(myTree.rootNode);
        cout << endl;

        cout << "Post-order traversal: ";
        myTree.printPostOrderTraversal(myTree.rootNode);
        cout << endl;

        cout << "Level-order traversal: ";
        myTree.printLevelOrderTraversal();
        cout << endl;

        cout << "Check existence: \n";
        cout << "Contains 12? " << (myTree.containsValue(12) ? "Yes" : "No") << endl;
        cout << "Contains 7? " << (myTree.containsValue(7) ? "Yes" : "No") << endl;

        cout << "\nRemoving leaf (20)...\n";
        myTree.removeValue(20);
        cout << "In-order after removing 20: ";
        myTree.printInOrderTraversal(myTree.rootNode);
        cout << endl;

        myTree.addValue(20); // Add it back for next test
        cout << "\nRemoving node with 1 child (15)...\n";
        myTree.removeValue(15);
        cout << "In-order after removing 15: ";
        myTree.printInOrderTraversal(myTree.rootNode);
        cout << endl;

        cout << "\nRemoving node with 2 children (10)...\n";
        myTree.removeValue(10);
        cout << "In-order after removing 10: ";
        myTree.printInOrderTraversal(myTree.rootNode);
        cout << endl;

        cout << "\nClearing tree...\n";
        myTree.clearTree();
        cout << "Tree empty? " << (myTree.rootNode == nullptr ? "Yes" : "No") << endl;
    }
    catch (const BSTException &e)
    {
        cerr << "[BST Exception caught] " << e.what() << endl;
    }
    catch (const exception &e)
    {
        cerr << "[General Exception caught] " << e.what() << endl;
    }

    getline(cin, consolePauseBuffer); // Pause screen
    clearConsoleScreen();
}

void runDoublyLinkedListTests()
{
    cout << "=== Executing Custom Doubly Linked List Tests ===" << endl;
    CustomDoublyLinkedList<int> myList;
    try
    {

        cout << "Appending values 1, 3...\n";
        myList.append(1);
        myList.append(3);
        cout << "Inserting 2 at index 1\n";
        myList.insertAtPosition(2, 1);

        cout << "Prepending (0) and Appending (4)...\n";
        myList.prepend(0);
        myList.append(4);

        cout << "Current list: ";
        myList.displayList();
        cout << "Size: " << myList.getCurrentSize() << endl;

        cout << "Clearing list, then adding range {5,6,7,8}...\n";
        myList.clearList();
        int arrRange[] = {5, 6, 7, 8};
        int nRange = sizeof(arrRange) / sizeof(arrRange[0]);
        myList.addRange(arrRange, nRange);
        myList.displayList();

        DoublyLinkedNode<int> *nodeRef3 = myList.getNodeReference(2); // Node with value 7 (index 2)
        cout << "InsertAfter(9, node(7))...\n";
        myList.insertAfterNode(9, nodeRef3); // 5 <-> 6 <-> 7 <-> 9 <-> 8
        myList.displayList();

        cout << "Remove(node(7))...\n";
        myList.removeSpecificNode(nodeRef3); // Remove the node that originally held 7
        myList.displayList();

        DoublyLinkedNode<int> *nodeRef0 = myList.getNodeReference(0); // Node with value 5 (index 0)
        cout << "InsertBefore(4, node(5))...\n";
        myList.insertBeforeNode(4, nodeRef0); // 4 <-> 5 <-> 9 <-> 8
        myList.displayList();

        cout << "RemoveAt(2)...\n";
        myList.removeAtPosition(2); // remove index 2 (value 9)
        myList.displayList();

        cout << "Append(9)...\n";
        myList.append(9);
        myList.displayList();

        cout << "RemoveAll(9)...\n";
        myList.removeAllOccurrences(9);
        myList.displayList();

        cout << "Reversing list...\n";
        myList.reverseList();
        myList.displayList();
    }
    catch (const out_of_range &e)
    {
        cerr << "[Out of Range Exception caught] " << e.what() << endl;
    }
    catch (const invalid_argument &e)
    {
        cerr << "[Invalid Argument Exception caught] " << e.what() << endl;
    }
    catch (const exception &e)
    {
        cerr << "[General Exception caught] " << e.what() << endl;
    }

    getline(cin, consolePauseBuffer);
    clearConsoleScreen();
}

void runSinglyLinkedListTests()
{
    cout << "=== Executing Custom Singly Linked List Tests ===" << endl;
    CustomSinglyLinkedList<int> myList;
    try
    {
        cout << "Appending 10, 20...\n";
        myList.append(10);
        myList.append(20);

        cout << "Prepend(5), AppendToTail(30)...\n";
        myList.prepend(5);
        myList.appendToTail(30);

        cout << "Current list: ";
        myList.displayList();
        cout << "Size: " << myList.getCurrentSize() << endl;

        cout << "RemoveAt(1)...\n";
        myList.removeAtPosition(1); // Removes 10
        myList.displayList();

        cout << "RemoveAll(30)...\n";
        myList.removeAllOccurrences(30);
        myList.displayList();

        cout << "AddRange({40, 50, 60})...\n";
        int arr[] = {40, 50, 60};
        int n = sizeof(arr) / sizeof(arr[0]);
        myList.addRange(arr, n);
        myList.displayList();

        cout << "GetNode(2) (value 60) and insert 25 after it...\n";
        SinglyLinkedNode<int> *node = myList.getNodeReference(2); // Node with value 60
        myList.insertAfterNode(25, node);                         // 5 -> 20 -> 40 -> 60 -> 25 -> nullptr
        myList.displayList();

        cout << "Remove the node that originally held 60...\n";
        myList.removeSpecificNode(node); // Removes the node that was 60
        myList.displayList();

        cout << "Check if list contains 20: " << (myList.contains(20) ? "Yes" : "No") << endl;
        cout << "Check if list contains 100: " << (myList.contains(100) ? "Yes" : "No") << endl;

        cout << "Clear list...\n";
        myList.clearList();
        myList.displayList();
        cout << "Size: " << myList.getCurrentSize() << endl;
    }
    catch (const out_of_range &e)
    {
        cerr << "[Out of Range Exception caught] " << e.what() << endl;
    }
    catch (const invalid_argument &e)
    {
        cerr << "[Invalid Argument Exception caught] " << e.what() << endl;
    }
    catch (const exception &e)
    {
        cerr << "[General Exception caught] " << e.what() << endl;
    }
    getline(cin, consolePauseBuffer);
    clearConsoleScreen();
}

void runHashTableTests()
{
    cout << "=== Executing Custom Hash Table Tests ===" << endl;
    CustomHashTable<int> myHashTable;

    cout << "Adding {\"one\":1, \"two\":2, \"three\":3}...\n";
    myHashTable.insertEntry("one", 1);
    myHashTable.insertEntry("two", 2);
    myHashTable.insertEntry("three", 3);

    cout << "=== Current Hash Table State ===" << endl;
    myHashTable.displayTable();

    // Retrieve and print values by key
    for (auto key : {"one", "two", "three", "four"})
    {
        auto valOpt = myHashTable.retrieveValue(key);
        if (valOpt.has_value())
        {
            cout << "\"" << key << "\" = " << valOpt.value() << endl;
        }
        else
        {
            cout << "\"" << key << "\" not found" << endl;
        }
    }

    // Find key by value
    auto keyOpt = myHashTable.findKeyByValue(2);
    if (keyOpt.has_value())
    {
        cout << "Key for value 2: \"" << keyOpt.value() << "\"" << endl;
    }
    else
    {
        cout << "Not found key for value 2" << endl;
    }

    // Remove an element
    try
    {
        myHashTable.removeEntry("two");
        cout << "\n=== After removing \"two\" ===" << endl;
        myHashTable.displayTable();
    }
    catch (const HashTableException &e)
    {
        cerr << "[Hash Table Exception caught] " << e.what() << endl;
    }

    // Test updating a value
    cout << "\nUpdating \"one\" to 10...\n";
    myHashTable.insertEntry("one", 10);
    myHashTable.displayTable();
    cout << "\"one\" = " << myHashTable.retrieveValue("one").value() << endl;

    getline(cin, consolePauseBuffer);
    clearConsoleScreen();
}

void runBinarySearchTests()
{
    cout << "=== Executing Custom Binary Search Tests ===" << endl;
    int sortedArray[] = {1, 5, 8, 12, 15, 20, 25, 30};
    int size = sizeof(sortedArray) / sizeof(sortedArray[0]);

    cout << "Array: {1, 5, 8, 12, 15, 20, 25, 30}\n";

    // Test standard search
    int target1 = 15;
    int index1 = performBinarySearch(sortedArray, size, target1, NONE);
    cout << "Target " << target1 << " found at index: " << index1 << endl;

    int target2 = 10;
    int index2 = performBinarySearch(sortedArray, size, target2, NONE);
    cout << "Target " << target2 << " found at index: " << index2 << endl;

    // Test with NEIGHBOR_CHECK (should pass for a sorted array)
    int target3 = 12;
    try
    {
        int index3 = performBinarySearch(sortedArray, size, target3, NEIGHBOR_CHECK);
        cout << "Target " << target3 << " found at index (with neighbor check): " << index3 << endl;
    }
    catch (const BinarySearchException &e)
    {
        cerr << "[Binary Search Exception caught] " << e.what() << endl;
    }

    // Test with PIVOT_CHECK (this specific check is unusual for a standard sorted array,
    // it's more for rotated arrays. For a simple sorted array, it might not trigger or might fail
    // depending on the exact pivot logic. Let's assume it's for a specific scenario.)
    // For demonstration, we'll use it, but it's likely to pass without error on a simple sorted array.
    int target4 = 20;
    try
    {
        int index4 = performBinarySearch(sortedArray, size, target4, PIVOT_CHECK);
        cout << "Target " << target4 << " found at index (with pivot check): " << index4 << endl;
    }
    catch (const BinarySearchException &e)
    {
        cerr << "[Binary Search Exception caught] " << e.what() << endl;
    }

    // Example of a scenario that might trigger NEIGHBOR_CHECK failure if array was not sorted
    // (This would require modifying the array, which we won't do here to keep it sorted)
    // int malformedArray[] = {1, 5, 8, 15, 12, 20, 25, 30}; // 15 > 12, would fail neighbor check
    // try {
    //     performBinarySearch(malformedArray, size, 12, NEIGHBOR_CHECK);
    // } catch (const BinarySearchException& e) {
    //     cerr << "[Binary Search Exception caught] " << e.what() << endl;
    // }

    getline(cin, consolePauseBuffer);
    clearConsoleScreen();
}

int main()
{
    runBinarySearchTreeTests();
    runSinglyLinkedListTests();
    runDoublyLinkedListTests();
    runHashTableTests();
    runBinarySearchTests(); // Added binary search tests
    return 0;
}