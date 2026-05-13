#include <iostream>
#include <chrono>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm>
#include <random>
#include <iomanip>
#include <cassert>
#include "hashtable.h"

using namespace std;

// Utility function to generate random strings
string generateRandomString(int length = 10) {
    static random_device rd;
    static mt19937 gen(rd());
    static uniform_int_distribution<> dis(97, 122); // a-z
    
    string result;
    for (int i = 0; i < length; i++) {
        result += static_cast<char>(dis(gen));
    }
    return result;
}

// Test basic functionality
void testBasicFunctionality(hashTable& table) {
    cout << "\n========== BASIC FUNCTIONALITY TESTS ==========" << endl;
    
    try {
        // Test insert
        cout << "Testing insert..." << endl;
        table.insert("key1", "value1");
        table.insert("key2", "value2");
        table.insert("key3", "value3");
        cout << "✓ Insert successful" << endl;
        
        // Test get
        cout << "Testing get..." << endl;
        string val = table.get("key1");
        assert(val == "value1");
        cout << "✓ Get successful: key1 = " << val << endl;
        
        // Test update
        cout << "Testing update..." << endl;
        string oldVal = table.insert("key1", "updated_value1");
        assert(oldVal == "value1");
        assert(table.get("key1") == "updated_value1");
        cout << "✓ Update successful" << endl;
        
        // Test remove
        cout << "Testing remove..." << endl;
        string removedVal = table.remove("key2");
        assert(removedVal == "value2");
        cout << "✓ Remove successful" << endl;
        
        cout << "✓ All basic tests passed!\n" << endl;
    } catch (exception& e) {
        cout << "✗ Error: " << e.what() << endl;
    }
}

// Test insertion performance
void testInsertionPerformance(hashTable& table, int numElements) {
    cout << "\n========== INSERTION PERFORMANCE TEST ==========" << endl;
    cout << "Inserting " << numElements << " elements..." << endl;
    
    vector<pair<string, string>> testData;
    
    // Generate test data
    auto genStart = chrono::high_resolution_clock::now();
    for (int i = 0; i < numElements; i++) {
        string key = "key_" + to_string(i);
        string val = "value_" + to_string(i);
        testData.push_back({key, val});
    }
    auto genEnd = chrono::high_resolution_clock::now();
    long long genTime = chrono::duration_cast<chrono::milliseconds>(genEnd - genStart).count();
    cout << "Generated " << numElements << " test pairs in " << genTime << "ms" << endl;
    
    // Measure insertion time
    auto insertStart = chrono::high_resolution_clock::now();
    for (const auto& pair : testData) {
        table.insert(pair.first, pair.second);
    }
    auto insertEnd = chrono::high_resolution_clock::now();
    
    long long insertTime = chrono::duration_cast<chrono::milliseconds>(insertEnd - insertStart).count();
    double avgInsertTime = (double)insertTime / numElements;
    
    cout << "Total insertion time: " << insertTime << "ms" << endl;
    cout << "Average time per insertion: " << fixed << setprecision(6) << avgInsertTime << "ms" << endl;
    cout << "Insertions per second: " << fixed << setprecision(0) << (1000.0 * numElements / insertTime) << endl;
}

// Test lookup performance
void testLookupPerformance(hashTable& table, int numElements) {
    cout << "\n========== LOOKUP PERFORMANCE TEST ==========" << endl;
    cout << "Looking up " << numElements << " elements..." << endl;
    
    auto lookupStart = chrono::high_resolution_clock::now();
    for (int i = 0; i < numElements; i++) {
        string key = "key_" + to_string(i);
        try {
            table.get(key);
        } catch (exception& e) {
            // Key not found
        }
    }
    auto lookupEnd = chrono::high_resolution_clock::now();
    
    long long lookupTime = chrono::duration_cast<chrono::milliseconds>(lookupEnd - lookupStart).count();
    double avgLookupTime = (double)lookupTime / numElements;
    
    cout << "Total lookup time: " << lookupTime << "ms" << endl;
    cout << "Average time per lookup: " << fixed << setprecision(6) << avgLookupTime << "ms" << endl;
    cout << "Lookups per second: " << fixed << setprecision(0) << (1000.0 * numElements / lookupTime) << endl;
}

// Test deletion performance
void testDeletionPerformance(hashTable& table, int numElements) {
    cout << "\n========== DELETION PERFORMANCE TEST ==========" << endl;
    cout << "Deleting " << numElements << " elements..." << endl;
    
    auto deleteStart = chrono::high_resolution_clock::now();
    for (int i = 0; i < numElements; i++) {
        string key = "key_" + to_string(i);
        try {
            table.remove(key);
        } catch (exception& e) {
            // Key not found
        }
    }
    auto deleteEnd = chrono::high_resolution_clock::now();
    
    long long deleteTime = chrono::duration_cast<chrono::milliseconds>(deleteEnd - deleteStart).count();
    double avgDeleteTime = (double)deleteTime / numElements;
    
    cout << "Total deletion time: " << deleteTime << "ms" << endl;
    cout << "Average time per deletion: " << fixed << setprecision(6) << avgDeleteTime << "ms" << endl;
    cout << "Deletions per second: " << fixed << setprecision(0) << (1000.0 * numElements / deleteTime) << endl;
}

// Test hash distribution
void testDistribution(hashTable& table, int numElements, int tableSize) {
    cout << "\n========== DISTRIBUTION ANALYSIS TEST ==========" << endl;
    cout << "Analyzing distribution of " << numElements << " elements in table of size " << tableSize << "..." << endl;
    
    vector<int> bucketLoad(tableSize, 0);
    
    // Insert elements and track distribution
    for (int i = 0; i < numElements; i++) {
        string key = "dist_key_" + to_string(i);
        int hashIdx = table.hash_func(key);
        if (hashIdx >= 0 && hashIdx < tableSize) {
            bucketLoad[hashIdx]++;
        }
        table.insert(key, "val_" + to_string(i));
    }
    
    // Calculate statistics
    int minLoad = *min_element(bucketLoad.begin(), bucketLoad.end());
    int maxLoad = *max_element(bucketLoad.begin(), bucketLoad.end());
    double avgLoad = (double)numElements / tableSize;
    
    // Calculate standard deviation
    double variance = 0.0;
    for (int load : bucketLoad) {
        variance += (load - avgLoad) * (load - avgLoad);
    }
    variance /= tableSize;
    double stdDev = sqrt(variance);
    
    // Count empty buckets
    int emptyBuckets = 0;
    int bucketsWithOneElement = 0;
    int bucketsWithMultipleElements = 0;
    for (int load : bucketLoad) {
        if (load == 0) emptyBuckets++;
        else if (load == 1) bucketsWithOneElement++;
        else bucketsWithMultipleElements++;
    }
    
    // Display results
    cout << "\nDistribution Statistics:" << endl;
    cout << "  Table size: " << tableSize << endl;
    cout << "  Elements inserted: " << numElements << endl;
    cout << "  Load factor: " << fixed << setprecision(4) << (double)numElements / tableSize << endl;
    cout << "  Average bucket load: " << fixed << setprecision(4) << avgLoad << endl;
    cout << "  Min bucket load: " << minLoad << endl;
    cout << "  Max bucket load: " << maxLoad << endl;
    cout << "  Standard deviation: " << fixed << setprecision(4) << stdDev << endl;
    cout << "  Empty buckets: " << emptyBuckets << " (" << fixed << setprecision(2) 
         << (100.0 * emptyBuckets / tableSize) << "%)" << endl;
    cout << "  Buckets with 1 element: " << bucketsWithOneElement << " (" 
         << fixed << setprecision(2) << (100.0 * bucketsWithOneElement / tableSize) << "%)" << endl;
    cout << "  Buckets with 2+ elements: " << bucketsWithMultipleElements << " (" 
         << fixed << setprecision(2) << (100.0 * bucketsWithMultipleElements / tableSize) << "%)" << endl;
    
    // Quality assessment
    cout << "\nDistribution Quality:" << endl;
    double diffFromIdeal = (stdDev / avgLoad) * 100;
    if (diffFromIdeal < 20) {
        cout << "  ✓ Excellent distribution (std dev " << fixed << setprecision(2) << diffFromIdeal << "% from ideal)" << endl;
    } else if (diffFromIdeal < 50) {
        cout << "  ~ Good distribution (std dev " << fixed << setprecision(2) << diffFromIdeal << "% from ideal)" << endl;
    } else {
        cout << "  ✗ Poor distribution (std dev " << fixed << setprecision(2) << diffFromIdeal << "% from ideal)" << endl;
    }
}

// Stress test
void stressTest(hashTable& table, int numElements) {
    cout << "\n========== STRESS TEST ==========" << endl;
    cout << "Running stress test with " << numElements << " operations..." << endl;
    
    vector<pair<string, string>> inserted;
    random_device rd;
    mt19937 gen(rd());
    
    auto stressStart = chrono::high_resolution_clock::now();
    
    for (int i = 0; i < numElements; i++) {
        string key = "stress_" + to_string(i);
        string val = "val_" + to_string(i);
        
        // Random operation: 70% insert, 20% get, 10% remove
        int operation = gen() % 100;
        
        try {
            if (operation < 70) {
                table.insert(key, val);
                inserted.push_back({key, val});
            } else if (operation < 90) {
                if (!inserted.empty()) {
                    int idx = gen() % inserted.size();
                    table.get(inserted[idx].first);
                }
            } else {
                if (!inserted.empty()) {
                    int idx = gen() % inserted.size();
                    table.remove(inserted[idx].first);
                    inserted.erase(inserted.begin() + idx);
                }
            }
        } catch (exception& e) {
            // Expected for some operations
        }
    }
    
    auto stressEnd = chrono::high_resolution_clock::now();
    long long stressTime = chrono::duration_cast<chrono::milliseconds>(stressEnd - stressStart).count();
    
    cout << "Completed " << numElements << " operations in " << stressTime << "ms" << endl;
    cout << "Average operation time: " << fixed << setprecision(6) 
         << (double)stressTime / numElements << "ms" << endl;
    cout << "Operations per second: " << fixed << setprecision(0) 
         << (1000.0 * numElements / stressTime) << endl;
}

// Test rehashing functionality by inserting many elements
void testRehashing(hashTable& table, int initialSize, int elementsToInsert) {
    cout << "\n========== REHASHING TEST ==========" << endl;
    cout << "Initial table size: " << initialSize << endl;
    cout << "Elements to insert: " << elementsToInsert << endl;
    cout << "This test inserts elements beyond initial capacity to trigger rehashing" << endl;
    
    try {
        vector<pair<string, string>> elements;
        
        cout << "\nInserting elements..." << endl;
        cout << "Element Count | Table Size | Load Factor (used/size)" << endl;
        cout << "----------- | ---------- | ----------------------" << endl;
        
        for (int i = 0; i < elementsToInsert; i++) {
            string key = "rehash_key_" + to_string(i);
            string val = "rehash_val_" + to_string(i);
            elements.push_back({key, val});
            
            table.insert(key, val);
            
            // Print status every 100 elements or on last element
            if ((i + 1) % 100 == 0 || i == elementsToInsert - 1) {
                double loadFactor = (double)table.used / table.size;
                cout << "          " << (i + 1) << " | "
                     << table.size << " | "
                     << fixed << setprecision(4) << loadFactor << endl;
            }
        }
        
        cout << "\n✓ Insertion phase completed" << endl;
        cout << "Final table size: " << table.size << endl;
        cout << "Final elements used: " << table.used << endl;
        double finalLoadFactor = (double)table.used / table.size;
        cout << "Final load factor: " << fixed << setprecision(4) << finalLoadFactor << endl;
        
        // Verify all elements are still accessible after rehashing
        cout << "\nVerifying all " << elements.size() << " elements are still accessible..." << endl;
        int verified = 0;
        int failed = 0;
        
        for (const auto& pair : elements) {
            try {
                string retrieved = table.get(pair.first);
                if (retrieved == pair.second) {
                    verified++;
                } else {
                    cout << "✗ Value mismatch for " << pair.first 
                         << " (expected: " << pair.second << ", got: " << retrieved << ")" << endl;
                    failed++;
                }
            } catch (exception& e) {
                cout << "✗ Could not find " << pair.first << endl;
                failed++;
            }
        }
        
        cout << "\nVerification Results:" << endl;
        cout << "✓ Successfully retrieved: " << verified << " elements" << endl;
        cout << "✗ Failed to retrieve: " << failed << " elements" << endl;
        
        if (verified == elements.size()) {
            cout << "\n✓ All rehashing tests passed! All elements remain accessible after growth.\n" << endl;
        } else {
            cout << "\n✗ WARNING: Some elements were lost or corrupted during rehashing!\n" << endl;
        }
        
    } catch (exception& e) {
        cout << "✗ Error during rehashing test: " << e.what() << endl;
    }
}

// Main test runner
int main() {
    cout << "\n╔════════════════════════════════════════════════════════╗" << endl;
    cout << "║       HASH TABLE PERFORMANCE & REHASHING TEST          ║" << endl;
    cout << "╚════════════════════════════════════════════════════════╝" << endl;
    
    // Test with different table sizes
    vector<int> tableSizes = {100, 1000};
    int insertElements = 10000;
    
    for (int tableSize : tableSizes) {
        cout << "\n" << string(60, '=') << endl;
        cout << "Testing with table size: " << tableSize << endl;
        cout << string(60, '=') << endl;
        
        hashTable table(tableSize);
        
        // Run all tests
        testBasicFunctionality(table);
        testInsertionPerformance(table, insertElements);
        testLookupPerformance(table, insertElements);
        testDeletionPerformance(table, insertElements);
    }
    
    // Distribution test with fresh table
    cout << "\n" << string(60, '=') << endl;
    cout << "Distribution Test (fresh table)" << endl;
    cout << string(60, '=') << endl;
    
    hashTable distTable(1000);
    testDistribution(distTable, 10000, 1000);
    
    // Rehashing test with small table that will trigger rehashing
    cout << "\n" << string(60, '=') << endl;
    cout << "Rehashing Test" << endl;
    cout << string(60, '=') << endl;
    
    hashTable rehashTable(64);  // Start with small table
    testRehashing(rehashTable, 64, 500);
    
    // Stress test
    cout << "\n" << string(60, '=') << endl;
    cout << "Stress Test" << endl;
    cout << string(60, '=') << endl;
    
    hashTable stressTableSmall(100);
    stressTest(stressTableSmall, 5000);
    
    hashTable stressTableLarge(1000);
    stressTest(stressTableLarge, 5000);
    
    cout << "\n" << string(60, '=') << endl;
    cout << "All tests completed!" << endl;
    cout << string(60, '=') << "\n" << endl;
    
    return 0;
}
