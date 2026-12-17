# MyVector

A small C++17 dynamic array. The template is in `include/myvector/vector.h`.
It uses `std::allocator` for raw storage and constructs only the elements in use.
The destructor destroys those elements and releases the storage.

| Operation | Time |
| --- | --- |
| Indexing with `[]` or checked `at()`, size, capacity, empty | O(1) |
| `push_back` with capacity doubling | Amortized O(1) |
| `pop_back` | O(1) |
| Indexed `insert` and `erase` | O(n) worst case |
| `reserve` when storage grows | O(n) |
| `resize` | O(n) in the larger of the old and new sizes |

Copies own independent storage. Moves transfer ownership. Both mutable and
const range-based loops use pointer iterators. Reallocation invalidates
all iterators and references.

`at`, `insert` and `erase` throw `std::out_of_range` for invalid indices.
Inserting at `size()` appends. Popping an empty vector does nothing.

If copying during growth fails, the temporary vector cleans up the partial
copy. A throwing move for a move-only type or a throwing assignment while
shifting elements can leave some elements changed.

## Build and run with g++ in PowerShell

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp -o demo.exe
.\demo.exe
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude tests/vector_test.cpp -o tests.exe
.\tests.exe
```

The example prints `20 30`. The assertion tests exit silently on success.
