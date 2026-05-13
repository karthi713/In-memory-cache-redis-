# Redis Hasher - Hash Table Implementation

A C++ implementation of an efficient hash table data structure with progressive rehashing capabilities, designed as a foundation for a Redis-like key-value store.

## Project Overview

This project implements a robust hash table system with the following features:

- **Dual Hash Table Design**: Implements two hash tables for seamless rehashing without stopping operations
- **Progressive Rehashing**: Performs rehashing incrementally during query operations to maintain performance
- **Key-Value Storage**: Stores string key-value pairs with collision handling
- **Dynamic Resizing**: Automatically rehashes when load factor exceeds threshold
- **Server Component**: Socket-based server interface (in development)

## Architecture

### Core Components

#### 1. **hashTable** (`hashtable.h`, `hashtable.cpp`)
The fundamental hash table implementation:
- Stores key-value pairs using separate chaining (collision resolution)
- Maintains size and used counters
- Provides `get()`, `insert()`, and `remove()` operations
- Uses configurable hash function for key distribution

#### 2. **Hasher** (`hasher.h`, `hasher.cpp`)
High-level wrapper managing hash table operations:
- Manages two hash tables for progressive rehashing
- Implements automatic rehashing when load factor exceeds threshold
- Provides incremental rehash steps during normal queries
- Exposes public API: `get()`, `insert()`, `remove()`

#### 3. **NodeEntry** (`NodeEntry.h`)
Represents individual key-value entries in the hash table.

#### 4. **Server** (`server.cpp`)
Network interface for the hash table system (socket-based communication).

## Build Instructions

### Prerequisites
- C++ compiler (g++, clang, etc.)
- Linux/Unix-like operating system
- Socket library support

### Compile

```bash
g++ -o hashtable_test hashtable_test.cpp hashtable.cpp hasher.cpp -std=c++11
```

### Run Tests

```bash
./hashtable_test
```

## Usage Example

```cpp
#include "hasher.h"

int main() {
    Hasher hasher(100);  // Initialize with size 100
    
    // Insert key-value pairs
    hasher.insert("name", "Alice");
    hasher.insert("age", "30");
    
    // Retrieve values
    string name = hasher.get("name");
    
    // Remove entries
    hasher.remove("age");
    
    return 0;
}
```

## Key Features

### Progressive Rehashing
- Triggered when load factor exceeds threshold
- Rehashing spread across multiple queries (configurable steps per query)
- Maintains availability during resize operations

### Load Factor Management
- Monitors the ratio of used slots to total size
- Automatically decides when rehashing is needed
- Prevents excessive collisions

### Configuration
- **rehashStepPerQuery**: Number of slots rehashed per query
- **loadFactor**: Threshold for triggering rehash
- **initialSize**: Starting hash table size

## File Structure

```
hasher/
├── hashtable.h          # Hash table interface
├── hashtable.cpp        # Hash table implementation
├── hasher.h             # Hasher interface
├── hasher.cpp           # Hasher implementation
├── NodeEntry.h          # Key-value entry structure
├── server.cpp           # Server interface (in development)
├── hashtable_test.cpp   # Unit tests
├── hashtable_test       # Compiled test executable
└── README.md            # This file
```

## Testing

The `hashtable_test.cpp` file contains unit tests for:
- Basic insert/get operations
- Key removal
- Hash table resizing
- Collision handling
- Rehashing functionality

Run tests with:
```bash
./hashtable_test
```

## Performance Characteristics

- **Average Insert/Get/Remove**: O(1)
- **Worst Case**: O(n) (with high collision rate)
- **Rehashing**: O(n) amortized across all operations

## Future Enhancements

- [ ] Complete server implementation with network protocol
- [ ] Add persistence layer (disk I/O)
- [ ] Implement TTL (Time-To-Live) for keys
- [ ] Add support for different data types
- [ ] Performance optimizations and benchmarking
- [ ] Thread-safe operations with locking mechanisms

## License

[Specify your license here]

## Author

[Your name/organization]
