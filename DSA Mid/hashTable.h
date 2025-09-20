#pragma once
#include <iostream>
#include <string>
#include <optional>
#include <vector>    // Using std::vector for dynamic buckets
#include <stdexcept> // For exceptions

using namespace std;

// Custom exception for HashTable operations
class HashTableException : public runtime_error
{
public:
    explicit HashTableException(const string &message) : runtime_error(message) {}
};

template <typename T>
struct KeyValuePair
{
    unsigned int hashValue; // Changed to unsigned int for better hash distribution
    string key;
    T value;

    KeyValuePair(unsigned int h, string k, T v) : hashValue(h), key(k), value(v) {}
    KeyValuePair() : hashValue(0), value(T{}) {} // Default constructor
};

template <typename T>
struct CustomHashTable
{
    // Using a prime number for table size for better distribution
    static const int TABLE_SIZE = 101;           // Increased size and made it a prime number
    vector<KeyValuePair<T>> buckets[TABLE_SIZE]; // Using std::vector for dynamic buckets (separate chaining)

    // A more robust hash function (DJB2 variant)
    unsigned int computeHash(const string &key) const
    {
        if (key.empty())
        {
            throw HashTableException("computeHash(): Key cannot be empty.");
        }
        unsigned int hash = 5381; // Initial prime
        for (char c : key)
        {
            hash = ((hash << 5) + hash) + c; // hash * 33 + c
        }
        return hash;
    }

    // Get value associated with a key
    optional<T> retrieveValue(string key) const
    {
        unsigned int h = computeHash(key);
        int bucketIndex = h % TABLE_SIZE;

        // Iterate through the bucket to find the key
        for (const auto &item : buckets[bucketIndex])
        {
            if (item.hashValue == h && item.key == key)
            {
                return item.value;
            }
        }
        // Key not found
        return {};
    }

    // Clear all entries from the hash table
    void clearAll()
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            buckets[i].clear();
        }
    }

    // Add a key-value pair to the hash table
    void insertEntry(string key, T value)
    {
        unsigned int h = computeHash(key);
        int bucketIndex = h % TABLE_SIZE;

        // Check for existing key and update value (optional, depending on desired behavior)
        for (auto &item : buckets[bucketIndex])
        {
            if (item.hashValue == h && item.key == key)
            {
                item.value = value; // Update existing value
                return;
            }
        }

        // Add new entry
        buckets[bucketIndex].push_back(KeyValuePair<T>(h, key, value));
    }

    // Print the contents of the hash table
    void displayTable() const
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            if (!buckets[i].empty())
            {
                cout << "Bucket " << i << ": ";
                for (const auto &item : buckets[i])
                {
                    cout << "(\"" << item.key << "\", " << item.value << ") ";
                }
                cout << endl;
            }
        }
    }

    // Remove a key-value pair from the hash table
    void removeEntry(string key)
    {
        unsigned int h = computeHash(key);
        int bucketIndex = h % TABLE_SIZE;

        for (auto it = buckets[bucketIndex].begin(); it != buckets[bucketIndex].end(); ++it)
        {
            if (it->hashValue == h && it->key == key)
            {
                buckets[bucketIndex].erase(it);
                return;
            }
        }
        throw HashTableException("removeEntry(): Key not found: " + key);
    }

    // Get key associated with a value (can be slow as it requires full scan)
    optional<string> findKeyByValue(T value) const
    {
        for (int i = 0; i < TABLE_SIZE; i++)
        {
            for (const auto &item : buckets[i])
            {
                if (item.value == value)
                {
                    return item.key;
                }
            }
        }
        return {}; // Value not found
    }
};