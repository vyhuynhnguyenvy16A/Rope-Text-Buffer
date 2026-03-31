#include "RopeTextBuffer.h"
template <typename T>
DoublyLinkedList<T>::DoublyLinkedList()
{
    // TODO
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList()
{
    // TODO
    Node *now = head;
    while (now)
    {
        Node *temp = now;
        now = now->next;
        delete temp;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
void DoublyLinkedList<T>::insertAtHead(T data)
{
    Node *new_node = new Node(data);
    new_node->next = head;
    if (head)
        head->prev = new_node;
    head = new_node;
    if (!tail)
        tail = head;
    count++;
}
template <typename T>
void DoublyLinkedList<T>::insertAtTail(T data)
{
    Node *newNode = new Node(data);
    newNode->prev = tail;
    if (tail)
        tail->next = newNode;
    tail = newNode;
    if (!head)
        head = tail;
    count++;
}
// TODO: implement other methods of DoublyLinkedList
template <typename T>
void DoublyLinkedList<T>::insertAt(int index, T data)
{
    if (index < 0 || index > count)
        throw std::out_of_range("Index is invalid!");
    if (index == 0)
        return insertAtHead(data);
    if (index == count)
        return insertAtTail(data);
    Node *curr = head;
    for (int i = 0; i < index; i++)
        curr = curr->next;

    Node *newNode = new Node(data);
    newNode->prev = curr->prev;
    newNode->next = curr;
    curr->prev->next = newNode;
    curr->prev = newNode;
    count++;
}
template <typename T>
void DoublyLinkedList<T>::deleteAt(int index)
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Index is invalid!");

    Node *curr = head;
    for (int i = 0; i < index; i++)
        curr = curr->next;

    if (curr->prev)
        curr->prev->next = curr->next;
    else
        head = curr->next;

    if (curr->next)
        curr->next->prev = curr->prev;
    else
        tail = curr->prev;

    delete curr;
    count--;
}
template <typename T>
T &DoublyLinkedList<T>::get(int index) const
{
    if (index < 0 || index >= count)
        throw std::out_of_range("Index is invalid!");

    Node *curr = head;
    for (int i = 0; i < index; i++)
        curr = curr->next;
    return curr->data;
}
template <typename T>
int DoublyLinkedList<T>::indexOf(T item) const
{
    Node *curr = head;
    int idx = 0;
    while (curr)
    {
        if (curr->data == item)
            return idx;
        curr = curr->next;
        idx++;
    }
    return -1;
}
template <typename T>
bool DoublyLinkedList<T>::contains(T item) const
{
    return indexOf(item) != -1;
}
template <typename T>
int DoublyLinkedList<T>::size() const
{
    return this->count;
}

template <typename T>
void DoublyLinkedList<T>::reverse()
{
    Node *curr = head;
    Node *temp = nullptr;
    while (curr)
    {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev;
    }

    temp = head;
    head = tail;
    tail = temp;
}
template <typename T>
typename DoublyLinkedList<T>::Node *DoublyLinkedList<T>::getHead() const
{
    return head;
}
template <typename T>
void DoublyLinkedList<T>::clear()
{
    typename DoublyLinkedList<T>::Node *current = head;

    while (current != nullptr)
    {
        typename DoublyLinkedList<T>::Node *next = current->next;

        delete current;
        current = next;
    }
    head = nullptr;
    tail = nullptr;
    count = 0;
}

template <typename T>
typename DoublyLinkedList<T>::Node *DoublyLinkedList<T>::getTail() const
{
    return tail;
}

template <typename T>
std::string DoublyLinkedList<T>::toString(std::string (*convert2str)(T &)) const
{
    std::ostringstream str;
    Node *curr = head;
    str << "[";
    while (curr)
    {
        if (convert2str)
            str << convert2str(curr->data);
        if (!convert2str)
        {
            throw std::invalid_argument("convert2str function must be provided!");
        }
        if (curr->next)
            str << ", ";
        curr = curr->next;
    }
    str << "]";
    return str.str();
}
// Chia danh sách làm đôi
template <>
typename DoublyLinkedList<char>::Node *DoublyLinkedList<char>::split(Node *head)
{
    if (!head || !head->next)
        return head;

    Node *slow = head;
    Node *fast = head->next;

    while (fast && fast->next)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    Node *second = slow->next;
    slow->next = nullptr;
    if (second)
        second->prev = nullptr;
    return second;
}

template <typename T>
void DoublyLinkedList<T>::setHead(typename DoublyLinkedList<T>::Node *newHead)
{
    head = newHead;
}
template <typename T>
void DoublyLinkedList<T>::setTail(typename DoublyLinkedList<T>::Node *newHead)
{
    tail = newHead;
}

// ----------------- DoublyLinkedList -----------------
Rope::Rope()
{
    // TODO
    root = nullptr;
}

Rope::~Rope()
{
    // TODO
    destroy(root);
}

Rope::Node::Node()
    : left(nullptr), right(nullptr), data(""), weight(0), height(1), balance(EH) {}

Rope::Node::Node(const std::string &s)
    : left(nullptr), right(nullptr), data(s), weight(static_cast<int>(s.size())), height(1), balance(EH) {}

bool Rope::Node::isLeaf() const
{
    return left == nullptr && right == nullptr;
}

int Rope::height(typename Rope::Node *node) const
{

    if (node)
    {
        return node->height;
    }
    else
    {
        return 0;
    }
}
int Rope::getTotalLength(typename Rope::Node *node) const
{
    // Nếu node là null
    if (!node)
        return 0;
    // Tổng độ dài
    return node->weight + getTotalLength(node->right);
}
// TODO: implement other methods of DoublyLinkedList
void Rope::update(typename Rope::Node *node)
{
    if (!node)
        return;
    if (node->isLeaf())
    {
        node->weight = node->data.length();
        node->height = 1;
        node->balance = Rope::Node::BalanceFactor::EH;
    }
    else
    {
        node->weight = getTotalLength(node->left);
        int high_left = height(node->left);
        int high_right = height(node->right);
        int balance_factor = high_left - high_right;
        if (high_left > high_right)
        {
            node->height = 1 + high_left;
        }
        else
        {
            node->height = 1 + high_right;
        }
        if (balance_factor > 0)
            node->balance = Rope::Node::BalanceFactor::LH;
        else if (balance_factor < 0)
            node->balance = Rope::Node::BalanceFactor::RH;
        else
            node->balance = Rope::Node::BalanceFactor::EH;
    }
}
typename Rope::Node *Rope::rotateLeft(typename Rope::Node *x)
{

    Node *y = x->right;

    x->right = y->left;

    y->left = x;

    update(x);

    update(y);

    return y;
}
typename Rope::Node *Rope::rotateRight(typename Rope::Node *y)
{

    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}
typename Rope::Node *Rope::rebalance(typename Rope::Node *node)
{
    if (!node)
        return nullptr;
    update(node);
    int balance_f = height(node->left) - height(node->right);
    if (balance_f > 1)
    {
        if (node->left->balance == Rope::Node::BalanceFactor::LH ||
            node->left->balance == Rope::Node::BalanceFactor::EH)
        {
            node = rotateRight(node);
        }
        else
        {
            // cây con trái lệch phải, xoay trái rồi xoay phải
            node->left = rotateLeft(node->left);
            node = rotateRight(node);
        }
    }
    else if (balance_f < -1)
    {

        if (node->right->balance == Rope::Node::BalanceFactor::RH ||
            node->right->balance == Rope::Node::BalanceFactor::EH)
        {
            node = rotateLeft(node);
        }
        else
        {
            //  cây con phải lệch trái, xoay phải rồi xoay trái
            node->right = rotateRight(node->right);
            node = rotateLeft(node);
        }
    }

    return node;
}

void Rope::split(typename Rope::Node *node, int index, typename Rope::Node *&outLeft, typename Rope::Node *&outRight)
{
    if (!node)
    {
        outLeft = nullptr;
        outRight = nullptr;
        return;
    }
    if (node->isLeaf())
    {
        string left_str1 = node->data.substr(0, index);
        string right_str1 = node->data.substr(index);
        if (left_str1.empty())
        {
            outLeft = nullptr;
        }
        else
        {
            outLeft = new Node(left_str1);
        }
        if (right_str1.empty())
        {
            outRight = nullptr;
        }
        else
        {
            outRight = new Node(right_str1);
        }
        delete node;
        return;
    }
    if (index <= node->weight)
    {
        Node *leftLeft = nullptr;
        Node *leftRight = nullptr;

        split(node->left, index, leftLeft, leftRight);

        outLeft = leftLeft;

        outRight = concatNodes(leftRight, node->right);

        outRight = rebalance(outRight);

        delete node;
    }
    else
    {
        // Nếu index > weigh
        Node *rightLeft = nullptr;
        Node *rightRight = nullptr;

        split(node->right, index - node->weight, rightLeft, rightRight);

        outLeft = concatNodes(node->left, rightLeft);

        outLeft = rebalance(outLeft);
        // Gán cây phải
        outRight = rightRight;

        delete node;
    }
}
typename Rope::Node *Rope::concatNodes(typename Rope::Node *left, typename Rope::Node *right)
{

    if (!left)
        return right;

    if (!right)
        return left;

    Node *new_concatNode = new Node();

    new_concatNode->left = left;

    new_concatNode->right = right;
    // Cập nhật
    update(new_concatNode);
    // Cân bằng
    return rebalance(new_concatNode);
}
char Rope::charAt(typename Rope::Node *node, int index) const
{

    if (!node)
        throw std::out_of_range("Index is invalid!");
    // Nếu là lá
    if (node->isLeaf())
    {

        if (index < 0 || index > node->data.length())
            throw std::out_of_range("Index is invalid!");
        // Trả ký tự tại index
        return node->data[index];
    }

    if (index < node->weight)
        return charAt(node->left, index);

    return charAt(node->right, index - node->weight);
}
string Rope::toString(typename Rope::Node *node) const
{

    if (!node)
        return "";

    if (node->isLeaf())
        return node->data;

    return toString(node->left) + toString(node->right);
}
void Rope::destroy(typename Rope::Node *&node)
{

    if (!node)
        return;

    destroy(node->left);

    destroy(node->right);

    delete node;

    node = nullptr;
}
void Rope::clear()
{
    destroy(root);
    root = nullptr;
}
string Rope::substring(typename Rope::Node *node, int start, int len) const
{
    if (!node)
        return "";

    if (node->isLeaf())
        return node->data.substr(start, len);

    if (start + len <= node->weight)
        return substring(node->left, start, len);

    if (start >= node->weight)
        return substring(node->right, start - node->weight, len);

    int leftLen = node->weight - start;
    // Nối chuỗi một mạch từ trái sang đến phải
    return substring(node->left, start, leftLen) + substring(node->right, 0, len - leftLen);
}
typename Rope::Node *Rope::buildFromString(const string &s)
{

    if (s.empty())
        return nullptr;
    // Bắt đầu với cây rỗng
    Node *res = nullptr;
    // Tách chuỗi thành các chunk với 8 ký tứ liền kề
    for (size_t i = 0; i < s.length(); i += CHUNK_SIZE)
    {

        string chunk = s.substr(i, CHUNK_SIZE);

        Node *leaf = new Node(chunk);
        // Nối lá vào cây kết quả
        res = concatNodes(res, leaf);
    }

    return res;
}
int Rope::findFirst(typename Rope::Node *node, char c, int do_doi) const
{

    if (!node)
        return -1;
    // Nếu là lá
    if (node->isLeaf())
    {

        size_t position_leaf = node->data.find(c);

        if (position_leaf != string::npos)
            return do_doi + static_cast<int>(position_leaf);

        return -1;
    }

    int left = findFirst(node->left, c, do_doi);

    if (left != -1)
        return left;

    return findFirst(node->right, c, do_doi + node->weight);
}
int Rope::countOccurrences(typename Rope::Node *node, char c) const
{

    if (!node)
        return 0;

    if (node->isLeaf())
    {
        int count = 0;

        for (size_t i = 0; i < node->data.length(); ++i)
        {
            if (node->data[i] == c)
                count++;
        }
        return count;
    }

    return countOccurrences(node->left, c) + countOccurrences(node->right, c);
}

void Rope::collectAll(typename Rope::Node *node, char c, int offset, int *positions, int &index) const
{

    if (!node)
        return;

    if (node->isLeaf())
    {

        for (size_t i = 0; i < node->data.length(); ++i)
        {

            if (node->data[i] == c)
            {
                positions[index] = offset + static_cast<int>(i);
                index++;
            }
        }
        return;
    }

    collectAll(node->left, c, offset, positions, index);
    // từ cây con , offset mới
    collectAll(node->right, c, offset + node->weight, positions, index);
}
int Rope::length() const
{

    return getTotalLength(root);
}

// Kiểm tra cây rỗng
bool Rope::empty() const
{

    if (root == nullptr)
        return true;
    return false;
}

// Truy cập ký tự tại index
char Rope::charAt(int index) const
{

    if (index < 0 || index >= length())
        throw std::out_of_range("Index is invalid!");

    return charAt(root, index);
}

string Rope::substring(int start, int length) const
{

    if (start < 0)
        throw std::out_of_range("Index is invalid!");
    if (length < 0 || start + length > this->length())
        throw std::out_of_range("Length is invalid!");
    return substring(root, start, length);
}

// Chèn chuỗi s tại index
void Rope::insert(int index, const string &s)
{

    if (s.empty())
        return;

    if (index < 0 || index > this->length())
        throw std::out_of_range("Index is invalid!");

    Node *L = nullptr;
    Node *R = nullptr;
    split(root, index, L, R);

    Node *M = buildFromString(s);

    root = concatNodes(L, M);

    root = concatNodes(root, R);
}

// Xóa đoạn từ start, dài length
void Rope::deleteRange(int start, int length)
{

    if (length < 0 || start + length > this->length())
        throw std::out_of_range("Length is invalid!");

    if (start < 0)
        throw std::out_of_range("Index is invalid!");

    Node *L = nullptr;
    Node *M = nullptr;
    Node *R = nullptr;
    split(root, start, L, M);
    split(M, length, M, R);

    destroy(M);

    root = concatNodes(L, R);
}

// Chuyển toàn bộ cây thành chuỗi
string Rope::toString() const
{

    return toString(root);
}

// ----------------- RopeTextBuffer -----------------
RopeTextBuffer::RopeTextBuffer()
{
    // TODO
    cursorPos = 0;
    history = new HistoryManager();
}

RopeTextBuffer::~RopeTextBuffer()
{
    // TODO
    delete history;
}
void RopeTextBuffer::clear()
{
    rope.clear();     // Xóa cây rope
    cursorPos = 0;    // Reset con trỏ
    history->clear(); // Xóa lịch sử
}
void RopeTextBuffer::insert(const string &s)
{

    int oldPos = cursorPos;

    rope.insert(cursorPos, s);
    cursorPos += s.length();

    history->addAction({"insert", oldPos, cursorPos, s});
}
void RopeTextBuffer::deleteRange(int length)
{

    if (cursorPos + length > rope.length() || length < 0)
        throw std::out_of_range("Length is invalid!");

    string deleted = rope.substring(cursorPos, length);
    int oldPos = cursorPos;
    rope.deleteRange(cursorPos, length);
    history->addAction({"delete", oldPos, cursorPos, deleted});
}
void RopeTextBuffer::replace(int length, const string &s)
{

    if (length < 0)
        throw std::out_of_range("Length is invalid!");

    if (length == 0)
    {
        insert(s);
        return;
    }

    string oldSub = rope.substring(cursorPos, length);

    int oldPos = cursorPos;

    rope.deleteRange(cursorPos, length);

    rope.insert(cursorPos, s);
    cursorPos = oldPos + s.length();
    history->addAction({"replace", oldPos, cursorPos, oldSub + s});
}
// TODO: implement other methods of TextBuffer
void RopeTextBuffer::moveCursorTo(int index)
{

    if (index < 0 || index > rope.length())
        throw std::out_of_range("Index is invalid!");

    int oldPos = cursorPos;

    cursorPos = index;
    history->addAction({"move", oldPos, cursorPos, "J"});
}
void RopeTextBuffer::moveCursorLeft()
{

    if (cursorPos == 0)
        throw cursor_error();
    int oldPos = cursorPos;
    cursorPos--;

    history->addAction({"move", oldPos, cursorPos, "L"});
}
void RopeTextBuffer::moveCursorRight()
{

    if (cursorPos >= rope.length())
        throw cursor_error();

    int oldPos = cursorPos;

    cursorPos++;
    history->addAction({"move", oldPos, cursorPos, "R"});
}
int RopeTextBuffer::getCursorPos() const
{

    return cursorPos;
}
string RopeTextBuffer::getContent() const
{
    // Gọi toString của Rope
    return rope.toString();
}
int RopeTextBuffer::findFirst(char c) const
{
    // Gọi hàm findFirst của Rope
    return rope.findFirst(rope.getRoot(), c, 0);
}
int *RopeTextBuffer::findAll(char c) const
{
    int count = rope.countOccurrences(rope.getRoot(), c); // Sử dụng getRoot()
    if (count == 0)
        return nullptr;

    int *arr = new int[count];
    int index = 0;
    rope.collectAll(rope.getRoot(), c, 0, arr, index); // Sử dụng getRoot()
    return arr;
}
void RopeTextBuffer::undo()
{
    // Bỏ qua nếu không có hành động để undo
    if (!history->canUndo())
        return;
    // Lấy hành động từ undo stack
    HistoryManager::Action a = history->popUndo();
    // Đảo ngược hành động
    if (a.actionName == "insert")
    {
        // Đảo chèn = xóa đoạn vừa chèn
        int len = a.data.length();
        rope.deleteRange(a.cursorBefore, len);
        cursorPos = a.cursorBefore;
    }
    else if (a.actionName == "delete")
    {
        // Đảo xóa = chèn lại chuỗi đã xóa
        rope.insert(a.cursorBefore, a.data);
        cursorPos = a.cursorBefore;
    }
    else if (a.actionName == "replace")
    {
        // Đảo thay thế = xóa chuỗi mới, chèn chuỗi cũ
        size_t sep = a.data.find('\0');
        if (sep != string::npos)
        {
            string oldSub = a.data.substr(0, sep);
            string newSub = a.data.substr(sep + 1);
            int lenNew = newSub.length();
            rope.deleteRange(a.cursorBefore, lenNew);
            rope.insert(a.cursorBefore, oldSub);
            cursorPos = a.cursorBefore;
        }
    }
    else if (a.actionName == "move")
    {
        // Đảo move = quay về vị trí cũ
        cursorPos = a.cursorBefore;
    }
    // Đẩy hành động vào redo stack
    history->pushRedo(a);
}

// Làm lại (redo)
void RopeTextBuffer::redo()
{
    // Bỏ qua nếu không có hành động để redo
    if (!history->canRedo())
        return;
    // Lấy hành động từ redo stack
    HistoryManager::Action a = history->popRedo();
    // Thực hiện lại hành động
    if (a.actionName == "insert")
    {
        rope.insert(a.cursorBefore, a.data);
        cursorPos = a.cursorAfter;
    }
    else if (a.actionName == "delete")
    {
        rope.deleteRange(a.cursorBefore, a.data.length());
        cursorPos = a.cursorAfter;
    }
    else if (a.actionName == "replace")
    {
        size_t sep = a.data.find('\0');
        if (sep != string::npos)
        {
            string oldSub = a.data.substr(0, sep);
            string newSub = a.data.substr(sep + 1);
            int lenOld = oldSub.length();
            rope.deleteRange(a.cursorBefore, lenOld);
            rope.insert(a.cursorBefore, newSub);
            cursorPos = a.cursorBefore + newSub.length();
        }
    }
    else if (a.actionName == "move")
    {
        cursorPos = a.cursorAfter;
    }
    // Đẩy hành động vào undo stack
    history->pushUndo(a);
}

// In lịch sử undo
void RopeTextBuffer::printHistory() const
{
    // Gọi hàm printHistory của HistoryManager
    history->printHistory();
}

// ----------------- HistoryManager -----------------
RopeTextBuffer::HistoryManager::HistoryManager()
{
    // TODO
}

RopeTextBuffer::HistoryManager::~HistoryManager()
{
    // TODO
    undoHistory.clear();
    redoHistory.clear();
}
bool RopeTextBuffer::HistoryManager::canUndo() const { return undoHistory.size() > 0; }

bool RopeTextBuffer::HistoryManager::canRedo() const { return redoHistory.size() > 0; }
void RopeTextBuffer::HistoryManager::addAction(const Action &a)
{
    undoHistory.insertAtTail(a);
}
void RopeTextBuffer::HistoryManager::printHistory() const
{
    std::cout << "[";
    auto node = undoHistory.getHead();
    bool first = true;
    while (node)
    {
        if (!first)
        {
            std::cout << ", ";
        }
        std::cout << "(" << node->data.actionName << ", " << node->data.cursorBefore << ", " << node->data.cursorAfter << ", " << node->data.data << ")";
        first = false;
        node = node->next;
    }
    std::cout << "]" << std::endl;
}

RopeTextBuffer::HistoryManager::Action RopeTextBuffer::HistoryManager::popUndo()
{

    Action a = undoHistory.get(undoHistory.size() - 1);
    undoHistory.deleteAt(undoHistory.size() - 1); // Xóa cuối
    redoHistory.insertAtTail(a);
    return a; // Trả action
}
RopeTextBuffer::HistoryManager::Action RopeTextBuffer::HistoryManager::popRedo()
{

    Action a = redoHistory.get(redoHistory.size() - 1);
    redoHistory.deleteAt(redoHistory.size() - 1);
    undoHistory.insertAtTail(a);
    return a;
}
string RopeTextBuffer::HistoryManager::actionToString(RopeTextBuffer::HistoryManager::Action &a)
{
    std::ostringstream oss;
    oss << "[" << a.actionName
        << ", before=" << a.cursorBefore
        << ", after=" << a.cursorAfter
        << ", data='" << a.data << "']";
    return oss.str();
}

void RopeTextBuffer::HistoryManager::clear()
{
    undoHistory.clear();
    redoHistory.clear();
}

template class DoublyLinkedList<RopeTextBuffer::HistoryManager::Action>;

// TODO: implement other methods of HistoryManager
template class DoublyLinkedList<int>;