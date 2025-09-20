#pragma once
#include <stdexcept>
#include <string> // For to_string in exceptions

// Custom exception for Binary Search operations
class BinarySearchException : public std::runtime_error
{
public:
    explicit BinarySearchException(const std::string &message) : std::runtime_error(message) {}
};

// Enum for different validation modes
enum SearchValidationMode
{
    NONE = 0,
    PIVOT_CHECK = 1,
    NEIGHBOR_CHECK = 2
};

// Function to perform binary search with optional validation modes
int performBinarySearch(const int sortedArray[], int arraySize, int targetValue, SearchValidationMode validationMode)
{
    int low = 0, high = arraySize - 1;
    int previousMid = -1; // To store the mid from the previous iteration for pivot checking

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (sortedArray[mid] == targetValue)
        {
            return mid; // Target found
        }

        // --- Validation Logic ---
        if (validationMode == PIVOT_CHECK && previousMid != -1)
        {
            // This pivot checking logic seems to imply a rotated sorted array or similar
            // and checks if the target is "between" the current and previous pivot in a specific way.
            // It's an unusual check for a standard binary search.
            if (sortedArray[mid] > sortedArray[previousMid] && targetValue < sortedArray[previousMid])
            {
                throw BinarySearchException("Pivot checking failed: expected smaller pivot for target.");
            }
            if (sortedArray[mid] < sortedArray[previousMid] && targetValue > sortedArray[previousMid])
            {
                throw BinarySearchException("Pivot checking failed: expected larger pivot for target.");
            }
        }
        previousMid = mid; // Update previousMid for the next iteration

        if (validationMode == NEIGHBOR_CHECK)
        {
            // Check immediate neighbors if they contain the target
            if (mid - 1 >= 0 && sortedArray[mid - 1] == targetValue)
                return mid - 1;
            if (mid + 1 < arraySize && sortedArray[mid + 1] == targetValue)
                return mid + 1;

            // Check if the array is locally "unsorted" around mid, which would fail a sorted array assumption
            if ((mid - 1 >= 0 && sortedArray[mid] < sortedArray[mid - 1]) ||
                (mid + 1 < arraySize && sortedArray[mid] > sortedArray[mid + 1]))
            {
                throw BinarySearchException("Neighbors checking failed: array not locally sorted.");
            }
        }
        // --- End Validation Logic ---

        // Standard binary search logic
        if (sortedArray[mid] < targetValue)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }
    return -1; // Target not found
}