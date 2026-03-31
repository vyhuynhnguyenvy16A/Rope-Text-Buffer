# 🪢 Rope Text Buffer

A high-performance text buffer implemented in **C++** using a **Rope data structure** (AVL-balanced binary tree), supporting O(log n) insert, delete, and query operations — with a full-featured text editor engine built on top.

---

## Overview

Standard `std::string` is inefficient for large documents — every insert or delete at an arbitrary position requires shifting all subsequent characters, giving **O(n)** time per operation.

This project replaces that with a **Rope**: a binary tree where each leaf stores a fixed-size chunk of text (8 chars), and each internal node tracks the total weight of its left subtree. This enables **O(log n)** operations regardless of document size.

On top of the Rope, a full **RopeTextBuffer** is built — mimicking a real text editor with cursor management, undo/redo history, and search operations.

---

## Architecture

```
RopeTextBuffer
├── Rope  (AVL-balanced binary tree, leaf chunk size = 8)
│   ├── insert(index, string)       O(log n)
│   ├── deleteRange(start, length)  O(log n)
│   ├── charAt(index)               O(log n)
│   ├── substring(start, length)    O(log n)
│   ├── findFirst(char)             O(n)
│   └── findAll(char)               O(n)
│
├── HistoryManager
│   ├── DoublyLinkedList<Action>  ← undo stack
│   └── DoublyLinkedList<Action>  ← redo stack
│
└── Cursor
    ├── moveCursorTo(index)
    ├── moveCursorLeft()
    └── moveCursorRight()
```

---

## Features

### Rope (Core Engine)

| Operation     | Complexity | Description                          |
| ------------- | ---------- | ------------------------------------ |
| `insert`      | O(log n)   | Insert string at any position        |
| `deleteRange` | O(log n)   | Delete a range of characters         |
| `charAt`      | O(log n)   | Access character at index            |
| `substring`   | O(log n)   | Extract a substring                  |
| `findFirst`   | O(n)       | Find first occurrence of a character |
| `findAll`     | O(n)       | Find all occurrences of a character  |
| `length`      | O(1)       | Total character count                |

### RopeTextBuffer (Editor Layer)

- **Cursor management** — move left, right, or jump to any position
- **Insert / Delete / Replace** at cursor position
- **Undo / Redo** — full action history via a custom `HistoryManager`
- **Search** — `findFirst` and `findAll` over the entire buffer

### DoublyLinkedList (Custom)

- Generic doubly linked list used internally by `HistoryManager`
- Supports insert at head/tail/index, delete, get, reverse, clear

---

## Project Structure

```
.
├── main.h                # Shared types & exception definitions (cursor_error)
├── main.cpp              # Entry point
├── RopeTextBuffer.h      # Class declarations: Rope, RopeTextBuffer, HistoryManager, DoublyLinkedList
├── RopeTextBuffer.cpp    # Full implementation
└── test_rope.cpp         # 72 test cases (no external framework required)
```

---

## 🧪 Running Tests

The test suite covers all three layers with **72 test cases** and requires no external framework.

**Linux / macOS**

```bash
g++ -std=c++17 -o test_rope test_rope.cpp RopeTextBuffer.cpp && ./test_rope
```

**Windows (CMD)**

```cmd
g++ -std=c++17 -o test_rope.exe test_rope.cpp RopeTextBuffer.cpp && test_rope.exe
```

Expected output:

```
=== DoublyLinkedList ===
  [ OK  ] dll_empty_list
  [ OK  ] dll_insert_at_head
  ...

=== Rope ===
  [ OK  ] rope_empty
  [ OK  ] rope_insert_simple
  ...

════════════════════════════════
  PASSED : 72
  FAILED : 0
  TOTAL  : 72
════════════════════════════════
```

### Test Coverage

| Section              | Tests | What's covered                                         |
| -------------------- | ----- | ------------------------------------------------------ |
| DoublyLinkedList     | 15    | insert/delete/get/reverse/clear, boundary & exception  |
| Rope                 | 28    | insert, delete, charAt, substring, find, AVL stress    |
| RopeTextBuffer basic | 10    | insert/delete/replace, cursor after operation          |
| Cursor movement      | 8     | moveTo/Left/Right, boundary exceptions                 |
| findFirst / findAll  | 6     | found, not found, empty buffer, multiple hits          |
| Undo / Redo          | 10    | undo insert/delete/move, redo, multi-undo, sequences   |
| HistoryManager       | 2     | canUndo/canRedo flags, clear                           |
| Integration          | 7     | combined workflows, large text (800 chars), edge cases |

---

## 💡 Key Design Decisions

**Why AVL instead of plain binary tree?**
Without balancing, repeated inserts at the same position degrade the tree to O(n). AVL rotations (LL, RR, LR, RL) keep height at O(log n) at all times.

**Why chunk size = 8?**
Small chunks keep the tree shallow while avoiding per-character node overhead. Chunk size 8 is a common tradeoff between memory and tree depth.

**Why `'\0'`-separated data in replace actions?**
The `HistoryManager` stores both the old and new substring in a single `data` field (`oldSub + '\0' + newSub`), avoiding the need for extra fields in the `Action` struct while still allowing full undo/redo of replacements.

**Why a custom DoublyLinkedList for HistoryManager?**
Using `std::stack` or `std::deque` would hide the internal structure. A custom DLL exposes full traversal and size queries needed for `printHistory()` and bounded-undo strategies.

---

## 🔧 Build Requirements

- C++17 or later
- g++ (MinGW on Windows, or GCC/Clang on Linux/macOS)
- No external libraries required

---

## 📖 Usage Example

```cpp
RopeTextBuffer buf;

// Insert text
buf.insert("Hello World");          // "Hello World", cursor at 11

// Move cursor and edit
buf.moveCursorTo(6);
buf.replace(5, "there");            // "Hello there", cursor at 11

// Search
int pos = buf.findFirst('t');       // pos = 6
int* all = buf.findAll('l');        // [2, 3, 9]
delete[] all;

// Undo / Redo
buf.undo();                         // back to "Hello World"
buf.redo();                         // "Hello there" again

// Cursor navigation
buf.moveCursorTo(0);
buf.moveCursorRight();              // cursor at 1
buf.moveCursorLeft();               // cursor at 0
```

---

## 👤 Author

**Huynh Nguyen Vy** — Year 3, Computer Science, HCMUT  
[github.com/vyhuynhnguyenvy16A](https://github.com/vyhuynhnguyenvy16A)
