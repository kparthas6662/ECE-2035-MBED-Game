// ============================================
// The HashTable class file
//
// Copyright 2023 Georgia Tech. All rights reserved.
// The materials provided by the instructor in this course are for
// the use of the students currently enrolled in the course.
// Copyrighted course materials may not be further disseminated.
// This file must NOT be made publicly available anywhere.
//==================================================================

/****************************************************************************
 * Include the Public Interface
 *
 * By including the public interface at the top of the file, the compiler can
 * enforce that the function declarations in the the header are not in
 * conflict with the definitions in the file. This is not a guarantee of
 * correctness, but it is better than nothing!
 ***************************************************************************/
#include "hash_table.h"

/****************************************************************************
 * Include other private dependencies
 *
 * These other modules are used in the implementation of the hash table module,
 * but are not required by users of the hash table.
 ***************************************************************************/
#include <stdlib.h> // For malloc and free
#include <stdio.h>  // For printf

/****************************************************************************
 * Hidden Definitions
 *
 * These definitions are not available outside of this file. However, because
 * the are forward declared in hash_table.h, the type names are
 * available everywhere and user code can hold pointers to these structs.
 ***************************************************************************/
/**
 * This structure represents an a hash table.
 * Use "HashTable" instead when you are creating a new variable. [See top comments]
 */
struct _HashTable
{
    /** The array of pointers to the head of a singly linked list, whose nodes
        are HashTableEntry objects */
    HashTableEntry **buckets;

    /** The hash function pointer */
    HashFunction hash;

    /** The number of buckets in the hash table */
    unsigned int num_buckets;
};

/**
 * This structure represents a hash table entry.
 * Use "HashTableEntry" instead when you are creating a new variable. [See top comments]
 */
struct _HashTableEntry
{
    /** The key for the hash table entry */
    unsigned int key;

    /** The value associated with this hash table entry */
    void *value;

    /**
     * A pointer pointing to the next hash table entry
     * NULL means there is no next entry (i.e. this is the tail)
     */
    HashTableEntry *next;
};

/****************************************************************************
 * Private Functions
 *
 * These functions are not available outside of this file, since they are not
 * declared in hash_table.h.
 ***************************************************************************/
/**
 * createHashTableEntry
 *
 * Helper function that creates a hash table entry by allocating memory for it on
 * the heap. It initializes the entry with key and value, initialize pointer to
 * the next entry as NULL, and return the pointer to this hash table entry.
 *
 * @param key The key corresponds to the hash table entry
 * @param value The value stored in the hash table entry
 * @return The pointer to the hash table entry
 */
static HashTableEntry *createHashTableEntry(unsigned int key, void *value)
{
    // TODO: Implement
    // 1. Create an initialize a new hash table entry given an input key and value
    //     Hint: how do we allocate memory in the heap?
    //     Note: Make sure to initialize the next pointer to null
    
    // 2. Return the new hash table entry

    // Initial malloc
    HashTableEntry* entry = (HashTableEntry*) malloc(sizeof(HashTableEntry));
    // Functioning computer check: if malloc doesn't work (points to NULL), gracefully exit after throwing an error message.
    // Really only happens if you have a potato for a computer or are using an mbed
    if (!entry) {
        printf("Malloc failed, exiting\n");
        exit(1);
    }
    // Fill in values (pointer to next is null)
    entry->value = value;
    entry->next = NULL;
    entry->key = key;

    // Return val
    return entry;
}

/**
 * findItem
 *
 * Helper function that checks whether there exists the hash table entry that
 * contains a specific key.
 *
 * @param hashTable The pointer to the hash table.
 * @param key The key corresponds to the hash table entry
 * @return The pointer to the hash table entry, or NULL if key does not exist
 */
static HashTableEntry *findItem(HashTable *hashTable, unsigned int key)
{
    // 1. Get the bucket number

    // 2. Get the head entry
    
    // 3. If there is nothing in the bucket, return NULL
    
    // 4. Loop through the hash table to find if the key matches
    //      4a. While you are not at end node of the hash table 
    //      4b. If the key is found, return the hash table entry
    //      4c. Otherwise, move to the next node
    
    // 5. Return NULL if the key is not present
    
    // Get index value
    unsigned int i = hashTable->hash(key);
    // Get head entry
    HashTableEntry* entry = hashTable->buckets[i];
    // Obligatory null check, return null if condition is satisfied
    if (!entry) {
        return NULL;
    }
    // Loop through chain of entries to find the one where key matches
    while (entry) {
        if (entry->key == key) {
            return entry;
        }
        entry = entry->next;
    }
    // Return null if not in linked list of entries (redundancy I think? I need to double check if I ever reach this state in practice)
    return NULL;
}

/****************************************************************************
 * Public Interface Functions
 *
 * These functions implement the public interface as specified in the header
 * file, and make use of the private functions and hidden definitions in the
 * above sections.
 ****************************************************************************/
// The createHashTable is provided for you as a starting point.
HashTable *createHashTable(HashFunction hashFunction, unsigned int numBuckets)
{
    // The hash table has to contain at least one bucket. Exit gracefully if
    // this condition is not met.
    if (numBuckets == 0)
    {
        printf("Hash table has to contain at least 1 bucket...\n");
        exit(1);
    }

    // Allocate memory for the new HashTable struct on heap.
    HashTable *newTable = (HashTable *)malloc(sizeof(HashTable));

    // Initialize the components of the new HashTable struct.
    newTable->hash = hashFunction;
    newTable->num_buckets = numBuckets;
    newTable->buckets = (HashTableEntry **)malloc(numBuckets * sizeof(HashTableEntry *));

    // As the new buckets are empty, init each bucket as NULL.
    unsigned int i;
    for (i = 0; i < numBuckets; ++i)
    {
        newTable->buckets[i] = NULL;
    }

    // Return the new HashTable struct.
    return newTable;
}

void destroyHashTable(HashTable *hashTable)
{
    // 1. Loop through each bucket of the hash table to remove all items.
    //      1a. set temp to be the first entry of the ith bucket
    //      1b. delete all entries
       
    // 2. Free buckets
    
    // 3. Free hash table
    
    // Loop through the set of buckets, going through each linked list chain and iteratively freeing each free node after re-referencing the head.
    for (unsigned int i = 0; i < hashTable->num_buckets; i++) {
        HashTableEntry* current = hashTable->buckets[i];
        HashTableEntry* temp;
        while (current) {
            temp = current->next;
            free(current->value);
            free(current);
            current = temp;
        }
        // Delete the current bucket
        hashTable->buckets[i] = NULL;
    }
    // Free memory associated with buckets and then free total hashTable
    free(hashTable->buckets);
    free(hashTable);
}

void *insertItem(HashTable *hashTable, unsigned int key, void *value)
{
    //1. First, we want to check if the key is present in the hash table.
        
    //2. If the key is present in the hash table, store new value and return old value

    //3. If not, create entry for new value and return NULL
    
    // Store a value to check if the entry already exists. If it does, update its value and return the previously stored value.
    HashTableEntry* itemCheck = findItem(hashTable, key);
    if (itemCheck) {
        void* prev = itemCheck->value;
        itemCheck->value = value;
        return prev;
    }
    // Create new entry to add
    HashTableEntry* entry = createHashTableEntry(key, value);
    // Get head index of a bucket and add the new entry to the head.
    unsigned int i = hashTable->hash(key);
    entry->next = hashTable->buckets[i];
    hashTable->buckets[i] = entry;
    return NULL;
}

void *getItem(HashTable *hashTable, unsigned int key)
{
    // **NOTE: DIfferences between Find and Get**
    // This function simply calls another function to FIND the item
    // based on the key, and check if the key exist and then return the item's value
    // to GET the value that corresponds to the key in the hash table.
 
 
    //1. First, we want to check if the key is present in the hash table.

    //2. If the key exist, return the value
    
    //3. If not. just return NULL

    // Use findItem to get an entry. If it exists, return its value. If not, return NULL.
    HashTableEntry* entry = findItem(hashTable, key);
    if (entry) {
        return entry->value;
    }
    return NULL;
}

void *removeItem(HashTable *hashTable, unsigned int key)
{
    //Remove the item in hash table based on the key and return the old value stored in it.
    //In other words, free the hash table entry from heap and return its old value
 
    //1. Get the bucket number and the head entry
    
    //2. If the head holds the key, change the head to the next value, and return the old value
    
    //3. If not the head, search for the key to be removed 
    
    //4. If the key is not present in the list, return NULL
    
    //5. Unlink node from the list, free, and return old value

    // Index for bucket
    unsigned int i = hashTable->hash(key);
    // Store the head of the bucket
    HashTableEntry* head = hashTable->buckets[i];
    // Obligatory null check
    if (!head) {
        return NULL;
    }
    HashTableEntry* temp;
    void* val;
    // Head has key: set temp val to head value, reassign values, return temp val
    if (head->key == key) {
        val = head->value;
        hashTable->buckets[i] = head->next;
        //free(head->value);
        free(head);
        return val;
    }
    // Head doesn't have key: iterate through chain associated with head until key is found then do same thing with
    // values and reassignment.
    while (head->next) {
        if (head->next->key == key) {
            temp = head->next;
            val = temp->value;
            head->next = temp->next;
            //free(temp->value);
            free(temp);
            return val;
        }
        head = head->next;
    }
    // Return NULL if not found
    return NULL;
}

void deleteItem(HashTable *hashTable, unsigned int key)
{
    //Delete the item in the hash table based on the key. 
    
    // **NOTE: DIfferences between Remove and Delete**
    // This function simply calls another function that REMOVES the item
    // based on the key, and then free its return value to DELETE it from the hash table
    // You're basically clearing the memory
 
    //1. Remove the entry and free the returned data

    // Get head index
    unsigned int i = hashTable->hash(key);
    HashTableEntry* head = hashTable->buckets[i];
    // Obligatory null check
    if (!head) {
        return;
    }
    HashTableEntry* temp;
    // Head has key: Free value, change next, free overal entry, return.
    if (head->key == key) {
        free(head->value);
        head->value = NULL;
        hashTable->buckets[i] = head->next;
        //free(head->value);
        free(head);
        return;
    }
    // Head doesn't have key: move through the chain until you find an entry with associated key, then do same stuff with freeing and
    // Changing next.
    while (head->next) {
        if (head->next->key == key) {
            temp = head->next;
            free(temp->value);
            temp->value = NULL;
            head->next = temp->next;
            //free(temp->value);
            free(temp);
            return;
        }
        head = head->next;
    }
    // Return if key not found.
    return;
}