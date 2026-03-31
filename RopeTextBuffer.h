
#ifndef ROPE_TEXTBUFFER_H
#define ROPE_TEXTBUFFER_H

#include "main.h"

/*
    Student can define other list data structures here
*/
template <typename T>
class DoublyLinkedList {
    // TODO: may provide some attributes
    private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(T d): data(d), prev(nullptr) , next(nullptr){}

    };
    Node* head;
    Node* tail;
    int count;
    Node* split(Node* head);
    Node* merge(Node* left, Node* right);
    Node* mergeSort(Node* node);
    
    Node* getTail() const;
    
    friend class TextBuffer;
public:
    DoublyLinkedList();
    ~DoublyLinkedList();
    Node* getHead() const;
    void clear();
    void insertAtHead(T data);
   
    void setHead(Node* newHead); 
    void setTail(Node* newTail);
    void insertAtTail(T data);
    
    void insertAt(int index, T data);
    void deleteAt(int index);
    T& get(int index) const;
  
    int indexOf(T item) const;
    bool contains(T item) const;
    int size() const;
    void reverse();
    string toString(string (*convert2str)(T&) = 0) const;
    
    
    

   
};
/**
 * Rope (AVL-based, fixed leaf chunk size = 8)
 */
class Rope {
public:
    static const int CHUNK_SIZE = 8;
    
private:
    class Node {
    public:
        enum BalanceFactor { LH = 1, EH = 0, RH = -1 };

    private:
        Node* left;
        Node* right;
        string data;
        int weight;
        int height;
        
        BalanceFactor balance;
        friend class Rope;
        Node();
        explicit Node(const string& s);
        bool isLeaf() const;
        
    };

    Node* root;
    void destroy(Node*& node);
    int height(Node* node) const;
    int getTotalLength(Node* node) const;
    void update(Node* node);
    Node* rotateLeft(Node* x);
    Node* rotateRight(Node* y);
    Node* rebalance(Node* node);
    void split(Node* node, int index, Node*& outLeft, Node*& outRight);
    Node* concatNodes(Node* left, Node* right);
    char charAt(Node* node, int index) const;
    string substring(Node*node, int start, int len) const;
    string toString(Node* node) const;
   
    
    
    public:

    Rope();
    ~Rope();
    void clear();
    Node* getRoot() const { return root; }
    void setRoot(Node* r) { root = r; }
    
    int length() const;
    bool empty() const;
    char charAt(int index) const;
    string substring(int start, int length) const;
    void insert(int index, const string& s);
    void deleteRange(int start, int length);
    Node* buildFromString(const string& s);
    int findFirst(typename Rope::Node* node, char c, int do_doi) const;
    int countOccurrences(typename Rope::Node* node, char c) const;
    void collectAll(typename Rope::Node* node, char c, int offset, int* positions, int& index) const;
    
    string toString() const;
   
#ifdef TESTING
    friend class TestHelper;
#endif
};

class RopeTextBuffer {
public:
    class HistoryManager; 

private:
    Rope rope;
    int cursorPos;
    HistoryManager* history;

public:
    RopeTextBuffer();
    ~RopeTextBuffer();
     void clear();
    void insert(const string& s);
    void deleteRange(int length);
    void replace(int length, const string& s);
    void moveCursorTo(int index);
    void moveCursorLeft();
    void moveCursorRight();
    int  getCursorPos() const;
    string getContent() const;
    int findFirst(char c) const;
    int* findAll(char c) const;
    void undo();
    void redo();
    void printHistory() const;
   
    
#ifdef TESTING
    friend class TestHelper;
#endif
};


class RopeTextBuffer::HistoryManager {
public:
    struct Action {
        string actionName;
        int cursorBefore;
        int cursorAfter;
        string data;
        bool operator==(const Action& other) const {
            return actionName == other.actionName &&
                   cursorBefore == other.cursorBefore &&
                   cursorAfter == other.cursorAfter &&
                   data == other.data;
        }
    };

    // TODO: may provide some attributes
    private:
    DoublyLinkedList<Action> undoHistory; 
    DoublyLinkedList<Action> redoHistory;

public:
    HistoryManager();
    ~HistoryManager();
    void clear();
    void addAction(const Action& a);
    bool canUndo() const;
    bool canRedo() const;
    void printHistory() const;
   string actionToString(Action &a);
    Action popUndo();
    Action popRedo();
    void pushRedo(const Action& a) { redoHistory.insertAtTail(a); }
    void pushUndo(const Action& a) { undoHistory.insertAtTail(a); }
    
  
#ifdef TESTING
    friend class TestHelper;
#endif
};

#endif // ROPE_TEXTBUFFER_H

