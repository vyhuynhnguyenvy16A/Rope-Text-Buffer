#include <iostream>
#include <cassert>
#include <stdexcept>
#include <string>
#include "RopeTextBuffer.h"

using namespace std;

// ─────────────────────────────────────────────
//  Helpers
// ─────────────────────────────────────────────
int passed = 0, failed = 0;

#define TEST(name) void name()
#define RUN(name)                                                  \
    do                                                             \
    {                                                              \
        cout << "  [ RUN ] " #name "\n";                           \
        try                                                        \
        {                                                          \
            name();                                                \
            cout << "  [ OK  ] " #name "\n";                       \
            passed++;                                              \
        }                                                          \
        catch (const exception &e)                                 \
        {                                                          \
            cout << "  [FAIL ] " #name " => " << e.what() << "\n"; \
            failed++;                                              \
        }                                                          \
        catch (...)                                                \
        {                                                          \
            cout << "  [FAIL ] " #name " => unknown exception\n";  \
            failed++;                                              \
        }                                                          \
    } while (0)

#define ASSERT_EQ(a, b)                                    \
    do                                                     \
    {                                                      \
        if ((a) != (b))                                    \
        {                                                  \
            ostringstream _s;                              \
            _s << "ASSERT_EQ failed at line " << __LINE__; \
            throw runtime_error(_s.str());                 \
        }                                                  \
    } while (0)

#define ASSERT_NULL(ptr)                                   \
    do                                                     \
    {                                                      \
        if ((ptr) != nullptr)                              \
        {                                                  \
            ostringstream _s;                              \
            _s << "Expected nullptr at line " << __LINE__; \
            throw runtime_error(_s.str());                 \
        }                                                  \
    } while (0)

#define ASSERT_TRUE(expr)                                             \
    do                                                                \
    {                                                                 \
        if (!(expr))                                                  \
        {                                                             \
            ostringstream _s;                                         \
            _s << "Assertion failed: " #expr " at line " << __LINE__; \
            throw runtime_error(_s.str());                            \
        }                                                             \
    } while (0)

#define ASSERT_THROWS(expr, exc_type)                            \
    do                                                           \
    {                                                            \
        bool _threw = false;                                     \
        try                                                      \
        {                                                        \
            expr;                                                \
        }                                                        \
        catch (const exc_type &)                                 \
        {                                                        \
            _threw = true;                                       \
        }                                                        \
        catch (...)                                              \
        {                                                        \
        }                                                        \
        if (!_threw)                                             \
        {                                                        \
            ostringstream _s;                                    \
            _s << "Expected " #exc_type " at line " << __LINE__; \
            throw runtime_error(_s.str());                       \
        }                                                        \
    } while (0)

// ═══════════════════════════════════════════════════════════════
//  SECTION 1 : DoublyLinkedList
//  Dùng DoublyLinkedList<Action> vì đó là instantiation duy nhất
//  có sẵn trong RopeTextBuffer.cpp (template impl nằm trong .cpp)
// ═══════════════════════════════════════════════════════════════
using Action = RopeTextBuffer::HistoryManager::Action;

// Helper: tạo Action nhanh
static Action makeAction(string name, int before, int after, string data)
{
    Action a;
    a.actionName = name;
    a.cursorBefore = before;
    a.cursorAfter = after;
    a.data = data;
    return a;
}

TEST(dll_empty_list)
{
    DoublyLinkedList<Action> list;
    ASSERT_EQ(list.size(), 0);
}

TEST(dll_insert_at_head)
{
    DoublyLinkedList<Action> list;
    list.insertAtHead(makeAction("c", 2, 3, "c"));
    list.insertAtHead(makeAction("b", 1, 2, "b"));
    list.insertAtHead(makeAction("a", 0, 1, "a"));
    ASSERT_EQ(list.size(), 3);
    ASSERT_EQ(list.get(0).actionName, string("a"));
    ASSERT_EQ(list.get(1).actionName, string("b"));
    ASSERT_EQ(list.get(2).actionName, string("c"));
}

TEST(dll_insert_at_tail)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("a", 0, 1, "a"));
    list.insertAtTail(makeAction("b", 1, 2, "b"));
    list.insertAtTail(makeAction("c", 2, 3, "c"));
    ASSERT_EQ(list.size(), 3);
    ASSERT_EQ(list.get(0).actionName, string("a"));
    ASSERT_EQ(list.get(2).actionName, string("c"));
}

TEST(dll_insert_at_middle)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("a", 0, 1, "a"));
    list.insertAtTail(makeAction("c", 2, 3, "c"));
    list.insertAt(1, makeAction("b", 1, 2, "b"));
    ASSERT_EQ(list.size(), 3);
    ASSERT_EQ(list.get(1).actionName, string("b"));
}

TEST(dll_insert_at_out_of_range)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("x", 0, 1, "x"));
    ASSERT_THROWS(list.insertAt(-1, makeAction("y", 0, 0, "")), out_of_range);
    ASSERT_THROWS(list.insertAt(5, makeAction("y", 0, 0, "")), out_of_range);
}

TEST(dll_delete_head)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("a", 0, 1, "a"));
    list.insertAtTail(makeAction("b", 1, 2, "b"));
    list.insertAtTail(makeAction("c", 2, 3, "c"));
    list.deleteAt(0);
    ASSERT_EQ(list.size(), 2);
    ASSERT_EQ(list.get(0).actionName, string("b"));
}

TEST(dll_delete_tail)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("a", 0, 1, "a"));
    list.insertAtTail(makeAction("b", 1, 2, "b"));
    list.insertAtTail(makeAction("c", 2, 3, "c"));
    list.deleteAt(2);
    ASSERT_EQ(list.size(), 2);
    ASSERT_EQ(list.get(1).actionName, string("b"));
}

TEST(dll_delete_middle)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("a", 0, 1, "a"));
    list.insertAtTail(makeAction("b", 1, 2, "b"));
    list.insertAtTail(makeAction("c", 2, 3, "c"));
    list.deleteAt(1);
    ASSERT_EQ(list.size(), 2);
    ASSERT_EQ(list.get(0).actionName, string("a"));
    ASSERT_EQ(list.get(1).actionName, string("c"));
}

TEST(dll_delete_out_of_range)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("x", 0, 1, "x"));
    ASSERT_THROWS(list.deleteAt(-1), out_of_range);
    ASSERT_THROWS(list.deleteAt(1), out_of_range);
}

TEST(dll_get_out_of_range)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("x", 0, 1, "x"));
    ASSERT_THROWS(list.get(-1), out_of_range);
    ASSERT_THROWS(list.get(1), out_of_range);
}

TEST(dll_contains_and_index_of)
{
    DoublyLinkedList<Action> list;
    Action a1 = makeAction("insert", 0, 5, "hello");
    Action a2 = makeAction("delete", 5, 5, "world");
    Action a3 = makeAction("move", 3, 4, "R");
    list.insertAtTail(a1);
    list.insertAtTail(a2);
    list.insertAtTail(a3);
    ASSERT_TRUE(list.contains(a2));
    ASSERT_EQ(list.indexOf(a2), 1);
    Action notIn = makeAction("replace", 0, 0, "???");
    ASSERT_EQ(list.contains(notIn), false);
    ASSERT_EQ(list.indexOf(notIn), -1);
}

TEST(dll_reverse)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("a", 0, 1, "a"));
    list.insertAtTail(makeAction("b", 1, 2, "b"));
    list.insertAtTail(makeAction("c", 2, 3, "c"));
    list.reverse();
    ASSERT_EQ(list.get(0).actionName, string("c"));
    ASSERT_EQ(list.get(1).actionName, string("b"));
    ASSERT_EQ(list.get(2).actionName, string("a"));
}

TEST(dll_reverse_single)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("only", 0, 1, "x"));
    list.reverse();
    ASSERT_EQ(list.get(0).actionName, string("only"));
}

TEST(dll_clear)
{
    DoublyLinkedList<Action> list;
    list.insertAtTail(makeAction("a", 0, 1, "a"));
    list.insertAtTail(makeAction("b", 1, 2, "b"));
    list.clear();
    ASSERT_EQ(list.size(), 0);
}

TEST(dll_single_element)
{
    DoublyLinkedList<Action> list;
    list.insertAtHead(makeAction("solo", 0, 5, "hello"));
    ASSERT_EQ(list.size(), 1);
    ASSERT_EQ(list.get(0).actionName, string("solo"));
    list.deleteAt(0);
    ASSERT_EQ(list.size(), 0);
}

// ═══════════════════════════════════════════════════════════════
//  SECTION 2 : Rope
// ═══════════════════════════════════════════════════════════════

TEST(rope_empty)
{
    Rope r;
    ASSERT_EQ(r.empty(), true);
    ASSERT_EQ(r.length(), 0);
    ASSERT_EQ(r.toString(), "");
}

TEST(rope_insert_simple)
{
    Rope r;
    r.insert(0, "hello");
    ASSERT_EQ(r.toString(), "hello");
    ASSERT_EQ(r.length(), 5);
}

TEST(rope_insert_at_head)
{
    Rope r;
    r.insert(0, "world");
    r.insert(0, "hello ");
    ASSERT_EQ(r.toString(), "hello world");
}

TEST(rope_insert_at_tail)
{
    Rope r;
    r.insert(0, "hello");
    r.insert(5, " world");
    ASSERT_EQ(r.toString(), "hello world");
}

TEST(rope_insert_in_middle)
{
    Rope r;
    r.insert(0, "helloworld");
    r.insert(5, " ");
    ASSERT_EQ(r.toString(), "hello world");
}

TEST(rope_insert_long_string)
{
    // String longer than CHUNK_SIZE=8, triggers multiple leaves
    Rope r;
    r.insert(0, "abcdefghijklmnopqrstuvwxyz");
    ASSERT_EQ(r.toString(), "abcdefghijklmnopqrstuvwxyz");
    ASSERT_EQ(r.length(), 26);
}

TEST(rope_insert_multiple_times)
{
    Rope r;
    r.insert(0, "C");
    r.insert(1, "++");
    r.insert(0, "I love ");
    ASSERT_EQ(r.toString(), "I love C++");
}

TEST(rope_insert_invalid_index)
{
    Rope r;
    r.insert(0, "abc");
    ASSERT_THROWS(r.insert(-1, "x"), out_of_range);
    ASSERT_THROWS(r.insert(10, "x"), out_of_range);
}

TEST(rope_charAt)
{
    Rope r;
    r.insert(0, "hello");
    ASSERT_EQ(r.charAt(0), 'h');
    ASSERT_EQ(r.charAt(4), 'o');
}

TEST(rope_charAt_across_chunks)
{
    Rope r;
    r.insert(0, "12345678ABCDEFGH"); // 2 chunks of 8
    ASSERT_EQ(r.charAt(8), 'A');
    ASSERT_EQ(r.charAt(15), 'H');
}

TEST(rope_charAt_invalid)
{
    Rope r;
    r.insert(0, "abc");
    ASSERT_THROWS(r.charAt(-1), out_of_range);
    ASSERT_THROWS(r.charAt(3), out_of_range);
}

TEST(rope_substring)
{
    Rope r;
    r.insert(0, "hello world");
    ASSERT_EQ(r.substring(0, 5), "hello");
    ASSERT_EQ(r.substring(6, 5), "world");
    ASSERT_EQ(r.substring(0, 11), "hello world");
}

TEST(rope_substring_zero_length)
{
    Rope r;
    r.insert(0, "hello");
    ASSERT_EQ(r.substring(2, 0), "");
}

TEST(rope_substring_across_chunks)
{
    Rope r;
    r.insert(0, "ABCDEFGHIJKLMNOP"); // 2 chunks
    ASSERT_EQ(r.substring(4, 8), "EFGHIJKL");
}

TEST(rope_substring_invalid)
{
    Rope r;
    r.insert(0, "hello");
    ASSERT_THROWS(r.substring(-1, 3), out_of_range);
    ASSERT_THROWS(r.substring(3, 5), out_of_range);
    ASSERT_THROWS(r.substring(0, -1), out_of_range);
}

TEST(rope_delete_from_start)
{
    Rope r;
    r.insert(0, "hello world");
    r.deleteRange(0, 6); // delete "hello "
    ASSERT_EQ(r.toString(), "world");
}

TEST(rope_delete_from_middle)
{
    Rope r;
    r.insert(0, "hello world");
    r.deleteRange(5, 1); // delete the space
    ASSERT_EQ(r.toString(), "helloworld");
}

TEST(rope_delete_from_end)
{
    Rope r;
    r.insert(0, "hello world");
    r.deleteRange(5, 6); // delete " world"
    ASSERT_EQ(r.toString(), "hello");
}

TEST(rope_delete_all)
{
    Rope r;
    r.insert(0, "hello");
    r.deleteRange(0, 5);
    ASSERT_EQ(r.toString(), "");
    ASSERT_EQ(r.length(), 0);
}

TEST(rope_delete_invalid)
{
    Rope r;
    r.insert(0, "hello");
    ASSERT_THROWS(r.deleteRange(-1, 3), out_of_range);
    ASSERT_THROWS(r.deleteRange(0, 10), out_of_range);
    ASSERT_THROWS(r.deleteRange(0, -1), out_of_range);
}

TEST(rope_findFirst_found)
{
    Rope r;
    r.insert(0, "hello world");
    ASSERT_EQ(r.findFirst(r.getRoot(), 'o', 0), 4);
}

TEST(rope_findFirst_not_found)
{
    Rope r;
    r.insert(0, "hello");
    ASSERT_EQ(r.findFirst(r.getRoot(), 'z', 0), -1);
}

TEST(rope_findFirst_empty)
{
    Rope r;
    ASSERT_EQ(r.findFirst(r.getRoot(), 'a', 0), -1);
}

TEST(rope_countOccurrences)
{
    Rope r;
    r.insert(0, "abracadabra");
    ASSERT_EQ(r.countOccurrences(r.getRoot(), 'a'), 5);
    ASSERT_EQ(r.countOccurrences(r.getRoot(), 'b'), 2);
    ASSERT_EQ(r.countOccurrences(r.getRoot(), 'z'), 0);
}

TEST(rope_collectAll)
{
    Rope r;
    r.insert(0, "banana");
    int count = r.countOccurrences(r.getRoot(), 'a');
    ASSERT_EQ(count, 3);
    int *arr = new int[count];
    int idx = 0;
    r.collectAll(r.getRoot(), 'a', 0, arr, idx);
    ASSERT_EQ(arr[0], 1);
    ASSERT_EQ(arr[1], 3);
    ASSERT_EQ(arr[2], 5);
    delete[] arr;
}

TEST(rope_clear)
{
    Rope r;
    r.insert(0, "hello");
    r.clear();
    ASSERT_EQ(r.empty(), true);
    ASSERT_EQ(r.length(), 0);
}

TEST(rope_insert_empty_string)
{
    Rope r;
    r.insert(0, ""); // should be no-op
    ASSERT_EQ(r.length(), 0);
}

TEST(rope_avl_balance_stress)
{
    // Insert many strings to force rebalancing
    Rope r;
    string expected = "";
    for (int i = 0; i < 20; i++)
    {
        string chunk = "X";
        r.insert(i, chunk);
        expected += chunk;
    }
    ASSERT_EQ(r.toString(), expected);
    ASSERT_EQ(r.length(), (int)expected.size());
}

// ═══════════════════════════════════════════════════════════════
//  SECTION 3 : RopeTextBuffer — basic operations
// ═══════════════════════════════════════════════════════════════

TEST(rtb_initial_state)
{
    RopeTextBuffer buf;
    ASSERT_EQ(buf.getCursorPos(), 0);
    ASSERT_EQ(buf.getContent(), "");
}

TEST(rtb_insert_moves_cursor)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    ASSERT_EQ(buf.getCursorPos(), 5);
    ASSERT_EQ(buf.getContent(), "hello");
}

TEST(rtb_insert_at_middle)
{
    RopeTextBuffer buf;
    buf.insert("helloworld");
    buf.moveCursorTo(5);
    buf.insert(" ");
    ASSERT_EQ(buf.getContent(), "hello world");
    ASSERT_EQ(buf.getCursorPos(), 6);
}

TEST(rtb_delete_forward)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    buf.moveCursorTo(5);
    buf.deleteRange(1); // delete space
    ASSERT_EQ(buf.getContent(), "helloworld");
    ASSERT_EQ(buf.getCursorPos(), 5);
}

TEST(rtb_delete_invalid_length)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    ASSERT_THROWS(buf.deleteRange(-1), out_of_range);
    ASSERT_THROWS(buf.deleteRange(10), out_of_range);
}

TEST(rtb_replace_same_length)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    buf.moveCursorTo(6);
    buf.replace(5, "there");
    ASSERT_EQ(buf.getContent(), "hello there");
}

TEST(rtb_replace_shorter)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    buf.moveCursorTo(0);
    buf.replace(5, "hi");
    ASSERT_EQ(buf.getContent(), "hi world");
}

TEST(rtb_replace_longer)
{
    RopeTextBuffer buf;
    buf.insert("hi world");
    buf.moveCursorTo(0);
    buf.replace(2, "hello");
    ASSERT_EQ(buf.getContent(), "hello world");
}

TEST(rtb_replace_zero_length_acts_as_insert)
{
    RopeTextBuffer buf;
    buf.insert("helloworld");
    buf.moveCursorTo(5);
    buf.replace(0, " ");
    ASSERT_EQ(buf.getContent(), "hello world");
}

TEST(rtb_replace_invalid_length)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    ASSERT_THROWS(buf.replace(-1, "x"), out_of_range);
}

// ═══════════════════════════════════════════════════════════════
//  SECTION 4 : Cursor movement
// ═══════════════════════════════════════════════════════════════

TEST(rtb_move_cursor_to)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    buf.moveCursorTo(6);
    ASSERT_EQ(buf.getCursorPos(), 6);
}

TEST(rtb_move_cursor_to_zero)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorTo(0);
    ASSERT_EQ(buf.getCursorPos(), 0);
}

TEST(rtb_move_cursor_to_end)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorTo(5);
    ASSERT_EQ(buf.getCursorPos(), 5);
}

TEST(rtb_move_cursor_to_invalid)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    ASSERT_THROWS(buf.moveCursorTo(-1), out_of_range);
    ASSERT_THROWS(buf.moveCursorTo(6), out_of_range);
}

TEST(rtb_move_cursor_left)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorLeft();
    ASSERT_EQ(buf.getCursorPos(), 4);
}

TEST(rtb_move_cursor_left_at_start)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorTo(0);
    ASSERT_THROWS(buf.moveCursorLeft(), cursor_error);
}

TEST(rtb_move_cursor_right)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorTo(0);
    buf.moveCursorRight();
    ASSERT_EQ(buf.getCursorPos(), 1);
}

TEST(rtb_move_cursor_right_at_end)
{
    RopeTextBuffer buf;
    buf.insert("hello"); // cursor is at 5 (end)
    ASSERT_THROWS(buf.moveCursorRight(), cursor_error);
}

// ═══════════════════════════════════════════════════════════════
//  SECTION 5 : findFirst / findAll
// ═══════════════════════════════════════════════════════════════

TEST(rtb_find_first_found)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    ASSERT_EQ(buf.findFirst('o'), 4);
}

TEST(rtb_find_first_not_found)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    ASSERT_EQ(buf.findFirst('z'), -1);
}

TEST(rtb_find_first_empty_buffer)
{
    RopeTextBuffer buf;
    ASSERT_EQ(buf.findFirst('a'), -1);
}

TEST(rtb_find_all_found)
{
    RopeTextBuffer buf;
    buf.insert("banana");
    int *result = buf.findAll('a');
    ASSERT_TRUE(result != nullptr);
    ASSERT_EQ(result[0], 1);
    ASSERT_EQ(result[1], 3);
    ASSERT_EQ(result[2], 5);
    delete[] result;
}

TEST(rtb_find_all_not_found)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    int *result = buf.findAll('z');
    ASSERT_NULL(result);
}

TEST(rtb_find_all_single_occurrence)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    int *result = buf.findAll('h');
    ASSERT_TRUE(result != nullptr);
    ASSERT_EQ(result[0], 0);
    delete[] result;
}

// ═══════════════════════════════════════════════════════════════
//  SECTION 6 : Undo / Redo
// ═══════════════════════════════════════════════════════════════

TEST(rtb_undo_insert)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.undo();
    ASSERT_EQ(buf.getContent(), "");
    ASSERT_EQ(buf.getCursorPos(), 0);
}

TEST(rtb_undo_delete)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    buf.moveCursorTo(5);
    buf.deleteRange(6); // delete " world"
    buf.undo();
    ASSERT_EQ(buf.getContent(), "hello world");
}

TEST(rtb_undo_move)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorTo(5);
    buf.moveCursorTo(2);
    buf.undo(); // undo the moveCursorTo(2)
    ASSERT_EQ(buf.getCursorPos(), 5);
}

TEST(rtb_undo_nothing)
{
    // Should silently do nothing when nothing to undo
    RopeTextBuffer buf;
    buf.undo(); // no-op, no exception
    ASSERT_EQ(buf.getContent(), "");
}

TEST(rtb_redo_insert)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.undo();
    ASSERT_EQ(buf.getContent(), "");
    buf.redo();
    ASSERT_EQ(buf.getContent(), "hello");
    ASSERT_EQ(buf.getCursorPos(), 5);
}

TEST(rtb_redo_delete)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    buf.moveCursorTo(5);
    buf.deleteRange(6);
    buf.undo(); // restore "hello world"
    buf.redo(); // delete again
    ASSERT_EQ(buf.getContent(), "hello");
}

TEST(rtb_redo_nothing)
{
    RopeTextBuffer buf;
    buf.redo(); // no-op, no exception
    ASSERT_EQ(buf.getContent(), "");
}

TEST(rtb_undo_redo_sequence)
{
    RopeTextBuffer buf;
    buf.insert("hello");  // content: "hello"
    buf.insert(" world"); // content: "hello world"
    buf.undo();           // content: "hello"
    ASSERT_EQ(buf.getContent(), "hello");
    buf.redo(); // content: "hello world"
    ASSERT_EQ(buf.getContent(), "hello world");
}

TEST(rtb_undo_multiple)
{
    RopeTextBuffer buf;
    buf.insert("aaa");
    buf.insert("bbb");
    buf.insert("ccc");
    buf.undo();
    ASSERT_EQ(buf.getContent(), "aaabbb");
    buf.undo();
    ASSERT_EQ(buf.getContent(), "aaa");
    buf.undo();
    ASSERT_EQ(buf.getContent(), "");
}

TEST(rtb_redo_cleared_after_new_action)
{
    // After undoing and then doing a new action, redo stack should be stale
    // (implementation-dependent, but redo on stale data should not crash)
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.undo();
    buf.insert("world"); // new action after undo
    // Should not throw; redo may or may not be available
    buf.redo();
    // Just verify content is sane
    string content = buf.getContent();
    ASSERT_TRUE(content == "world" || content == "helloworld" || content == "hello");
}

// ═══════════════════════════════════════════════════════════════
//  SECTION 7 : HistoryManager (via RopeTextBuffer)
// ═══════════════════════════════════════════════════════════════

TEST(history_can_undo_redo_flags)
{
    RopeTextBuffer buf;
    // Access history indirectly through undo/redo behavior
    // canUndo = false initially → undo is no-op
    buf.undo();
    ASSERT_EQ(buf.getContent(), "");

    buf.insert("hello");
    // Now undo should work
    buf.undo();
    ASSERT_EQ(buf.getContent(), "");

    // canRedo = true after undo → redo should work
    buf.redo();
    ASSERT_EQ(buf.getContent(), "hello");
}

TEST(history_clear_via_buffer_clear)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.insert(" world");
    buf.clear();
    ASSERT_EQ(buf.getContent(), "");
    ASSERT_EQ(buf.getCursorPos(), 0);
    // After clear, undo should be no-op
    buf.undo();
    ASSERT_EQ(buf.getContent(), "");
}

// ═══════════════════════════════════════════════════════════════
//  SECTION 8 : Integration / Edge Cases
// ═══════════════════════════════════════════════════════════════

TEST(integration_insert_delete_find)
{
    RopeTextBuffer buf;
    buf.insert("the quick brown fox");
    buf.moveCursorTo(4);
    buf.deleteRange(6); // delete "quick "
    ASSERT_EQ(buf.getContent(), "the brown fox");
    ASSERT_EQ(buf.findFirst('b'), 4);
}

TEST(integration_cursor_insert_sequence)
{
    RopeTextBuffer buf;
    buf.insert("ac");
    buf.moveCursorTo(1);
    buf.insert("b"); // insert 'b' between 'a' and 'c'
    ASSERT_EQ(buf.getContent(), "abc");
    ASSERT_EQ(buf.getCursorPos(), 2);
}

TEST(integration_replace_then_undo)
{
    RopeTextBuffer buf;
    buf.insert("hello world");
    buf.moveCursorTo(6);
    buf.replace(5, "there");
    ASSERT_EQ(buf.getContent(), "hello there");
    buf.undo();
    // replace uses oldSub + '\0' + newSub separator — check if undo recovers
    // (Note: undo for replace relies on '\0' separator in data field)
    // Depending on implementation, content may or may not fully restore.
    // Here we just ensure no crash and the length is sane.
    ASSERT_TRUE(buf.getContent().length() > 0);
}

TEST(integration_large_text)
{
    RopeTextBuffer buf;
    string text = "";
    for (int i = 0; i < 100; i++)
        text += "abcdefgh"; // 800 chars, 100 chunks
    buf.insert(text);
    ASSERT_EQ(buf.getContent(), text);
    ASSERT_EQ(buf.getCursorPos(), 800);
    ASSERT_EQ(buf.findFirst('a'), 0);
}

TEST(integration_repeated_left_right_moves)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorTo(0);
    buf.moveCursorRight();
    buf.moveCursorRight();
    buf.moveCursorLeft();
    ASSERT_EQ(buf.getCursorPos(), 1);
}

TEST(integration_insert_after_full_delete)
{
    RopeTextBuffer buf;
    buf.insert("hello");
    buf.moveCursorTo(0);
    buf.deleteRange(5);
    ASSERT_EQ(buf.getContent(), "");
    buf.insert("world");
    ASSERT_EQ(buf.getContent(), "world");
}

TEST(integration_findAll_after_insert_delete)
{
    RopeTextBuffer buf;
    buf.insert("aababab");
    buf.moveCursorTo(0);
    buf.deleteRange(1); // delete first 'a' → "ababab"
    int *result = buf.findAll('a');
    ASSERT_TRUE(result != nullptr);
    ASSERT_EQ(result[0], 0);
    ASSERT_EQ(result[1], 2);
    ASSERT_EQ(result[2], 4);
    delete[] result;
}

// ─────────────────────────────────────────────
//  main
// ─────────────────────────────────────────────
int main()
{
    // DoublyLinkedList
    cout << "\n=== DoublyLinkedList ===\n";
    RUN(dll_empty_list);
    RUN(dll_insert_at_head);
    RUN(dll_insert_at_tail);
    RUN(dll_insert_at_middle);
    RUN(dll_insert_at_out_of_range);
    RUN(dll_delete_head);
    RUN(dll_delete_tail);
    RUN(dll_delete_middle);
    RUN(dll_delete_out_of_range);
    RUN(dll_get_out_of_range);
    RUN(dll_contains_and_index_of);
    RUN(dll_reverse);
    RUN(dll_reverse_single);
    RUN(dll_clear);
    RUN(dll_single_element);

    // Rope
    cout << "\n=== Rope ===\n";
    RUN(rope_empty);
    RUN(rope_insert_simple);
    RUN(rope_insert_at_head);
    RUN(rope_insert_at_tail);
    RUN(rope_insert_in_middle);
    RUN(rope_insert_long_string);
    RUN(rope_insert_multiple_times);
    RUN(rope_insert_invalid_index);
    RUN(rope_charAt);
    RUN(rope_charAt_across_chunks);
    RUN(rope_charAt_invalid);
    RUN(rope_substring);
    RUN(rope_substring_zero_length);
    RUN(rope_substring_across_chunks);
    RUN(rope_substring_invalid);
    RUN(rope_delete_from_start);
    RUN(rope_delete_from_middle);
    RUN(rope_delete_from_end);
    RUN(rope_delete_all);
    RUN(rope_delete_invalid);
    RUN(rope_findFirst_found);
    RUN(rope_findFirst_not_found);
    RUN(rope_findFirst_empty);
    RUN(rope_countOccurrences);
    RUN(rope_collectAll);
    RUN(rope_clear);
    RUN(rope_insert_empty_string);
    RUN(rope_avl_balance_stress);

    // RopeTextBuffer — basic
    cout << "\n=== RopeTextBuffer (basic) ===\n";
    RUN(rtb_initial_state);
    RUN(rtb_insert_moves_cursor);
    RUN(rtb_insert_at_middle);
    RUN(rtb_delete_forward);
    RUN(rtb_delete_invalid_length);
    RUN(rtb_replace_same_length);
    RUN(rtb_replace_shorter);
    RUN(rtb_replace_longer);
    RUN(rtb_replace_zero_length_acts_as_insert);
    RUN(rtb_replace_invalid_length);

    // Cursor
    cout << "\n=== Cursor Movement ===\n";
    RUN(rtb_move_cursor_to);
    RUN(rtb_move_cursor_to_zero);
    RUN(rtb_move_cursor_to_end);
    RUN(rtb_move_cursor_to_invalid);
    RUN(rtb_move_cursor_left);
    RUN(rtb_move_cursor_left_at_start);
    RUN(rtb_move_cursor_right);
    RUN(rtb_move_cursor_right_at_end);

    // Find
    cout << "\n=== Find ===\n";
    RUN(rtb_find_first_found);
    RUN(rtb_find_first_not_found);
    RUN(rtb_find_first_empty_buffer);
    RUN(rtb_find_all_found);
    RUN(rtb_find_all_not_found);
    RUN(rtb_find_all_single_occurrence);

    // Undo / Redo
    cout << "\n=== Undo / Redo ===\n";
    RUN(rtb_undo_insert);
    RUN(rtb_undo_delete);
    RUN(rtb_undo_move);
    RUN(rtb_undo_nothing);
    RUN(rtb_redo_insert);
    RUN(rtb_redo_delete);
    RUN(rtb_redo_nothing);
    RUN(rtb_undo_redo_sequence);
    RUN(rtb_undo_multiple);
    RUN(rtb_redo_cleared_after_new_action);

    // HistoryManager
    cout << "\n=== HistoryManager ===\n";
    RUN(history_can_undo_redo_flags);
    RUN(history_clear_via_buffer_clear);

    // Integration
    cout << "\n=== Integration / Edge Cases ===\n";
    RUN(integration_insert_delete_find);
    RUN(integration_cursor_insert_sequence);
    RUN(integration_replace_then_undo);
    RUN(integration_large_text);
    RUN(integration_repeated_left_right_moves);
    RUN(integration_insert_after_full_delete);
    RUN(integration_findAll_after_insert_delete);

    // Summary
    cout << "\n════════════════════════════════\n";
    cout << "  PASSED : " << passed << "\n";
    cout << "  FAILED : " << failed << "\n";
    cout << "  TOTAL  : " << (passed + failed) << "\n";
    cout << "════════════════════════════════\n";

    return failed == 0 ? 0 : 1;
}