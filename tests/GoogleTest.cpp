#include <cmath>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <gtest/gtest.h>

#include "../structs/Stack/Stack.h"
#include "../structs/Array/Array.h"
#include "../structs/Queue/Queue.h"
#include "../structs/SLL/SinglyLinkedList.h"
#include "../structs/DLL/DoublyLinkedList.h"
#include "../structs/FBT/FullBinaryTree.h"
#include "../structs/ChainingHash/ChainingHash.h"
#include "../structs/OpenAddrHash/OpenAddrHash.h"

using namespace std;

// Работа с потоком I/O
class OutputRedirect {
    streambuf* oldBuffer;
    stringstream newBuffer;

public:
    OutputRedirect() {
        oldBuffer = cout.rdbuf();
        cout.rdbuf(newBuffer.rdbuf());
    }
    ~OutputRedirect() {
        cout.rdbuf(oldBuffer);
    }

    string getOutput() const {
        return newBuffer.str();
    }

    void clear() {
        newBuffer.str("");
        newBuffer.clear();
    }
};


// ---------------------- STACK -------------------------

class StackTest : public ::testing::Test {
protected:
    Stack st;
};

TEST_F(StackTest, PushPopTest) {
    st.push("10");
    st.push("777");
    st.push("smth");

    EXPECT_EQ(st.top(), "smth");
    EXPECT_EQ(st.pop(), "smth");
    EXPECT_EQ(st.pop(), "777");
}

TEST_F(StackTest, PrintTest) {
    OutputRedirect redirect;
    st.push("1");
    st.push("2");
    st.push("3");
    st.push("4");
    st.push("5");
    st.push("6");

    st.print();
    string output = redirect.getOutput();
    string expected = "top -> 6 -> 5 -> 4 -> 3 -> 2 -> 1 -> bottom\n";

    EXPECT_EQ(output, expected);
}


// ---------------------- ARRAY -------------------------

class ArrayTest : public ::testing::Test {
protected:
    Array arr;
};

TEST_F(ArrayTest, PushBackDeleteTest) {
    arr.pushBack("1");
    arr.pushBack("2");
    arr.pushBack("3");
    arr.pushBack("4");

    EXPECT_TRUE(arr.pushBack("5"));
    EXPECT_EQ(arr.length(), 5);

    arr.deleteByIndex(1);
    EXPECT_EQ(arr.length(), 4);
    EXPECT_FALSE(arr.deleteByIndex(5));
}

TEST_F(ArrayTest, DoubleCapacityTest) {
    Array arr(3);
    arr.pushBack("1");
    arr.pushBack("2");
    arr.pushBack("3");

    EXPECT_LE(arr.length(), arr.cap());

    arr.pushBack("4");
    arr.pushBack("5");

    EXPECT_LE(arr.length(), arr.cap());
}

TEST_F(ArrayTest, PushByIndexTest) {
    Array arr(5);
    OutputRedirect redirect;
    arr.pushBack("1");
    arr.pushBack("2");

    EXPECT_FALSE(arr.pushByIndex("3", 3));
    EXPECT_TRUE(arr.pushByIndex("3", 1));

    arr.pushBack("4");
    arr.pushByIndex("5", 0);
    EXPECT_LE(arr.length(), arr.cap());
}

TEST_F(ArrayTest, IndexTests) {
    Array arr;
    arr.pushBack("1");
    arr.pushBack("2");
    arr.pushBack("3");
    arr.pushBack("4");
    arr.pushBack("5");

    arr.swapByIndex("100", 3);
    {
        OutputRedirect redirect;
        arr.print();
        string output = redirect.getOutput();
        string expected = "1 2 3 100 5\n";
        EXPECT_EQ(output, expected);
    }

    EXPECT_EQ(arr.getByIndex(2), "3");
    EXPECT_EQ(arr.getByIndex(5), "");
    EXPECT_FALSE(arr.swapByIndex("???", 10));
}


// ------------------ QUEUE -----------------------------

class QueueTest : public ::testing::Test {
protected:
    Queue q;
};

TEST_F(QueueTest, EnqueueDequeueTests) {
    q.enqueue("hello");
    q.enqueue("hi");
    q.enqueue("welcome");

    {
        OutputRedirect redirect;
        q.print();
        string output = redirect.getOutput();
        string expected = "hello hi welcome \n";
        EXPECT_EQ(output, expected);
    }

    {
        OutputRedirect redirect;
        q.dequeue();
        q.enqueue("wassup");
        q.print();
        string output = redirect.getOutput();
        string expected = "hi welcome wassup \n";
        EXPECT_EQ(output, expected);
    }
}

TEST_F(QueueTest, EmptyQueueTests) {
    q.enqueue("seeya");
    EXPECT_EQ(q.length(), 1);

    q.dequeue();

    {
        OutputRedirect redirect;
        q.print();
        string output = redirect.getOutput();
        string expected = "Очередь пустая\n";
        EXPECT_EQ(output, expected);
    }
}


// ------------------ SINGLY LINKED LIST -----------------------------

class SLLTest : public ::testing::Test {
protected:
    SinglyLinkedList sll;
};

TEST_F(SLLTest, InsertAtHeadTailTest) {
    sll.insertAtHead("1");
    sll.insertAtHead("2");
    sll.insertAtTail("3");
    sll.insertAtTail("4");
    sll.insertAtHead("5");

    {
        OutputRedirect redirect;
        sll.print();
        string output = redirect.getOutput();
        string expected = "5 2 1 3 4 \n";
        EXPECT_EQ(output, expected);
    }
}

TEST_F(SLLTest, InsertBeforeTests) {
    {
        OutputRedirect redirect;
        sll.insertBefore("1", "2");
        string output = redirect.getOutput();
        string expected = "Список пустой, вставка невозможна\n";
        EXPECT_EQ(output, expected);
    }

    sll.insertAtTail("1");
    sll.insertAtTail("2");
    sll.insertAtTail("3");
    sll.insertAtTail("4");
    sll.insertBefore("3", "5");
    sll.insertBefore("1", "6");     // Вставка перед головой

    {
        OutputRedirect redirect;
        sll.print();
        string output = redirect.getOutput();
        string expected = "6 1 2 5 3 4 \n";
        EXPECT_EQ(output, expected);

        redirect.clear();
        sll.insertBefore("10", "20");
        output = redirect.getOutput();
        expected = "Заданное значение 10 не найдено\n";
        EXPECT_EQ(output, expected);
    }
}

TEST_F(SLLTest, InsertAfterTests) {
    {
        OutputRedirect redirect;
        sll.insertAfter("1", "2");
        string output = redirect.getOutput();
        string expected = "Список пустой, вставка невозможна\n";
        EXPECT_EQ(output, expected);
    }

    sll.insertAtTail("1");
    sll.insertAtTail("2");
    sll.insertAtTail("3");
    sll.insertAtTail("4");
    sll.insertAfter("3", "5");
    sll.insertAfter("5", "6");

    {
        OutputRedirect redirect;
        sll.print();
        string output = redirect.getOutput();
        string expected = "1 2 3 5 6 4 \n";
        EXPECT_EQ(output, expected);
    }
}

TEST_F(SLLTest, DeleteTests) {
    {
        OutputRedirect redirect;
        sll.deleteHead();
        string output = redirect.getOutput();
        string expected = "Список пуст\n";
        EXPECT_EQ(output, expected);

        redirect.clear();
        sll.deleteTail();
        output = redirect.getOutput();
        EXPECT_EQ(output, expected);

        redirect.clear();
        sll.deleteBefore("2");
        output = redirect.getOutput();
        expected = "Недостаточно элементов для удаления\n";
        EXPECT_EQ(output, expected);

        redirect.clear();
        sll.deleteAfter("2");
        output = redirect.getOutput();
        expected = "Список пустой, удаление невозможно\n";
        EXPECT_EQ(output, expected);

        redirect.clear();
        sll.deleteByValue("2");
        output = redirect.getOutput();
        EXPECT_EQ(output, "");
    }

    sll.insertAtHead("1");      // *
    sll.deleteTail();

    sll.insertAtTail("2");      // *
    sll.insertAtTail("3");
    sll.insertAtTail("4");      // *
    sll.insertAtTail("5");
    sll.insertAtTail("6");      // *
    sll.insertAtTail("7");      // *
    sll.insertAtTail("8");
    sll.insertAtTail("9");      // *

    sll.deleteHead();
    sll.deleteTail();
    sll.deleteBefore("3");
    sll.deleteBefore("8");
    sll.deleteAfter("3");
    sll.deleteByValue("6");
    {
        OutputRedirect redirect;
        sll.print();
        string output = redirect.getOutput();
        string expected = "3 5 8 \n";
        EXPECT_EQ(output, expected);
    }
}

TEST_F(SLLTest, SearchTests) {
    int foundElement = sll.searchByValue("1");
    EXPECT_EQ(foundElement, -1);

    sll.insertAtTail("2");
    sll.insertAtTail("3");
    sll.insertAtTail("4");
    foundElement = sll.searchByValue("4");
    EXPECT_EQ(foundElement, 2);

    foundElement = sll.searchByValue("10");
    EXPECT_EQ(foundElement, -1);
}


// ------------------ DOUBLY LINKED LIST -----------------------------

class DLLTest : public ::testing::Test {
protected:
    DoublyLinkedList dll;
};

TEST_F(DLLTest, EmptyListOperations) {
    EXPECT_EQ(dll.searchByValue("A"), -1);
    EXPECT_NO_THROW(dll.print());
    EXPECT_NO_THROW(dll.printReverse());

    EXPECT_NO_THROW(dll.deleteHead());
    EXPECT_NO_THROW(dll.deleteTail());
    EXPECT_NO_THROW(dll.deleteByValue("A"));
    EXPECT_NO_THROW(dll.deleteBefore("A"));
    EXPECT_NO_THROW(dll.deleteAfter("A"));
}

TEST_F(DLLTest, InsertHeadAndTail) {
    dll.insertAtHead("B");
    EXPECT_EQ(dll.searchByValue("B"), 0);

    dll.insertAtHead("A");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("B"), 1);

    dll.insertAtTail("C");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("B"), 1);
    EXPECT_EQ(dll.searchByValue("C"), 2);

    dll.insertAtTail("D");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("B"), 1);
    EXPECT_EQ(dll.searchByValue("C"), 2);
    EXPECT_EQ(dll.searchByValue("D"), 3);
}

TEST_F(DLLTest, InsertBeforeAndAfter) {
    dll.insertAtTail("A");
    dll.insertAtTail("C");
    dll.insertAtTail("D");

    // Вставка в середину
    dll.insertAfter("A", "B");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("B"), 1);
    EXPECT_EQ(dll.searchByValue("C"), 2);
    EXPECT_EQ(dll.searchByValue("D"), 3);

    // Вставка после хвоста
    dll.insertAfter("D", "E");
    EXPECT_EQ(dll.searchByValue("D"), 3);
    EXPECT_EQ(dll.searchByValue("E"), 4);

    // Вставка до головы
    dll.insertBefore("A", "Z");
    EXPECT_EQ(dll.searchByValue("Z"), 0);
    EXPECT_EQ(dll.searchByValue("A"), 1);

    // Вставка до элемента в середине
    dll.insertBefore("C", "X");
    EXPECT_EQ(dll.searchByValue("B"), 2);
    EXPECT_EQ(dll.searchByValue("X"), 3);
    EXPECT_EQ(dll.searchByValue("C"), 4);

    dll.insertBefore("NonExistent", "W");
    dll.insertAfter("NonExistent", "W");

    EXPECT_EQ(dll.searchByValue("W"), -1);
    EXPECT_EQ(dll.searchByValue("X"), 3);
}

TEST_F(DLLTest, DeleteHeadAndTail) {
    dll.insertAtTail("A");
    dll.insertAtTail("B");
    dll.insertAtTail("C");

    dll.deleteHead();
    EXPECT_EQ(dll.searchByValue("B"), 0);
    EXPECT_EQ(dll.searchByValue("C"), 1);
    EXPECT_EQ(dll.searchByValue("A"), -1);

    dll.deleteTail();
    EXPECT_EQ(dll.searchByValue("B"), 0);
    EXPECT_EQ(dll.searchByValue("C"), -1);

    dll.deleteHead();
    EXPECT_EQ(dll.searchByValue("B"), -1);
    EXPECT_EQ(dll.searchByValue("A"), -1);
    EXPECT_EQ(dll.searchByValue("C"), -1);

    EXPECT_NO_THROW(dll.deleteHead());
    EXPECT_NO_THROW(dll.deleteTail());
}

TEST_F(DLLTest, DeleteByValue) {
    dll.insertAtTail("A");
    dll.insertAtTail("B");
    dll.insertAtTail("C");
    dll.insertAtTail("D");
    dll.insertAtTail("E");

    dll.deleteByValue("C");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("B"), 1);
    EXPECT_EQ(dll.searchByValue("D"), 2);
    EXPECT_EQ(dll.searchByValue("E"), 3);
    EXPECT_EQ(dll.searchByValue("C"), -1);

    dll.deleteByValue("A");
    EXPECT_EQ(dll.searchByValue("B"), 0);
    EXPECT_EQ(dll.searchByValue("D"), 1);
    EXPECT_EQ(dll.searchByValue("E"), 2);
    EXPECT_EQ(dll.searchByValue("A"), -1);

    dll.deleteByValue("E");
    EXPECT_EQ(dll.searchByValue("B"), 0);
    EXPECT_EQ(dll.searchByValue("D"), 1);
    EXPECT_EQ(dll.searchByValue("E"), -1);

    dll.deleteByValue("Z");
    EXPECT_EQ(dll.searchByValue("B"), 0);
    EXPECT_EQ(dll.searchByValue("D"), 1);
}

TEST_F(DLLTest, DeleteBeforeAndAfter) {
    dll.insertAtTail("A");
    dll.insertAtTail("B");
    dll.insertAtTail("C");
    dll.insertAtTail("D");
    dll.insertAtTail("E");

    dll.deleteAfter("B");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("B"), 1);
    EXPECT_EQ(dll.searchByValue("D"), 2);
    EXPECT_EQ(dll.searchByValue("E"), 3);
    EXPECT_EQ(dll.searchByValue("C"), -1);

    dll.deleteAfter("D");
    EXPECT_EQ(dll.searchByValue("E"), -1);

    dll.deleteBefore("D");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("D"), 1);
    EXPECT_EQ(dll.searchByValue("B"), -1);

    EXPECT_NO_THROW(dll.deleteBefore("A"));
    EXPECT_EQ(dll.searchByValue("A"), 0);

    dll.deleteAfter("A");
    EXPECT_EQ(dll.searchByValue("A"), 0);
    EXPECT_EQ(dll.searchByValue("D"), -1);
}

TEST_F(DLLTest, PrintTests) {
    dll.insertAtTail("1");
    dll.insertAtTail("2");
    dll.insertAtTail("3");
    dll.insertAtTail("4");

    {
        OutputRedirect redirect;
        dll.print();
        string output = redirect.getOutput();
        string expected = "1 2 3 4 \n";
        EXPECT_EQ(output, expected);

        redirect.clear();
        dll.printReverse();
        output = redirect.getOutput();
        expected = "4 3 2 1 \n";
        EXPECT_EQ(output, expected);
    }
}


// ------------------ FULL BINARY TREE ------------------------------

class BinaryTreeTest : public ::testing::Test {
protected:
    Tree fbt;
};

TEST_F(BinaryTreeTest, InsertTests) {
    EXPECT_TRUE(fbt.insertNode(15));
    fbt.insertNode(10);
    fbt.insertNode(25);
    fbt.insertNode(13);
    fbt.insertNode(20);
    {
        OutputRedirect redirect;
        fbt.preOrder();
        string output = redirect.getOutput();
        string expected = "15 10 13 25 20 \n";
        EXPECT_EQ(output, expected);

        redirect.clear();
        fbt.inOrder();
        output = redirect.getOutput();
        expected = "10 13 15 20 25 \n";
        EXPECT_EQ(output, expected);

        redirect.clear();
        fbt.postOrder();
        output = redirect.getOutput();
        expected = "13 10 20 25 15 \n";
        EXPECT_EQ(output, expected);
    }

    EXPECT_FALSE(fbt.insertNode(20));
}

TEST_F(BinaryTreeTest, SearchIsFullTests) {
    fbt.insertNode(27);
    fbt.insertNode(20);
    fbt.insertNode(35);
    fbt.insertNode(14);
    fbt.insertNode(26);
    fbt.insertNode(30);
    fbt.insertNode(44);

    EXPECT_TRUE(fbt.isFullBinary());
    fbt.insertNode(29);
    EXPECT_FALSE(fbt.isFullBinary());

    EXPECT_TRUE(fbt.searchNode(20));
    EXPECT_FALSE(fbt.searchNode(100));
}


// ------------------ Chaining Hash Map ------------------------------

class ChainingHashTest : public ::testing::Test {
protected:
    ChainingHash<int, string> ch;
};

TEST_F(ChainingHashTest, PutTest) {
    EXPECT_TRUE(ch.put(1, "one"));
    ch.put(2, "two");
    ch.put(3, "three");

    EXPECT_TRUE(ch.put(2, "update"));
}

TEST_F(ChainingHashTest, GetTest) {
    EXPECT_EQ(ch.get(1), nullptr);

    ch.put(1, "one");
    string* val = ch.get(1);
    EXPECT_NE(val, nullptr);
}

TEST_F(ChainingHashTest, RemoveTest) {
    ChainingHash<int, string> ch(3);
    ch.put(1, "one");
    ch.put(11, "eleven");
    ch.put(21, "twenty_one");

    ch.remove(11);
    EXPECT_NE(ch.get(1), nullptr);
    EXPECT_EQ(ch.get(11), nullptr);
    EXPECT_NE(ch.get(21), nullptr);

    ch.remove(1);
    EXPECT_EQ(ch.get(1), nullptr);
    EXPECT_NE(ch.get(21), nullptr);

    ch.remove(21);
    EXPECT_EQ(ch.get(21), nullptr);
}

TEST_F(ChainingHashTest, DifferentTypesTest) {
    ChainingHash<int, int> intHash;
    intHash.put(1, 100);
    int* intValue = intHash.get(1);
    ASSERT_NE(intValue, nullptr);
    EXPECT_EQ(*intValue, 100);

    ChainingHash<int, string> intStringHash;
    intStringHash.put(1, "test");
    string* stringValue = intStringHash.get(1);
    ASSERT_NE(stringValue, nullptr);
    EXPECT_EQ(*stringValue, "test");

    ChainingHash<string, int> stringIntHash;
    stringIntHash.put("key1", 42);
    int* stringIntValue = stringIntHash.get("key1");
    ASSERT_NE(stringIntValue, nullptr);
    EXPECT_EQ(*stringIntValue, 42);

    ChainingHash<string, string> stringStringHash;
    stringStringHash.put("key1", "value1");
    string* stringStringValue = stringStringHash.get("key1");
    ASSERT_NE(stringStringValue, nullptr);
    EXPECT_EQ(*stringStringValue, "value1");
}

TEST_F(ChainingHashTest, PrintTest) {
    ChainingHash<int, string> oah;
    EXPECT_NO_THROW(oah.print());

    oah.put(1, "one");
    oah.put(2, "two");
    EXPECT_NO_THROW(oah.print());

    ChainingHash<int, string> smallTable(3);
    smallTable.put(1, "one");
    smallTable.put(4, "four");
    smallTable.put(7, "seven");
    EXPECT_NO_THROW(smallTable.print());
}

TEST_F(ChainingHashTest, AdditionalTests) {
    {
        ChainingHash<int, int> defaultTable;
        ChainingHash<int, int> customTable(20);
    }
    const int TEST_CAPACITY = 5;

    ChainingHash<int, int> intTable(TEST_CAPACITY);
    EXPECT_TRUE(intTable.put(1, 10));
    EXPECT_TRUE(intTable.put(2, 20));
    EXPECT_EQ(*intTable.get(1), 10);
    EXPECT_TRUE(intTable.put(1, 100));
    EXPECT_EQ(*intTable.get(1), 100);

    intTable.remove(1);
    EXPECT_EQ(intTable.get(1), nullptr);

    ChainingHash<int, string> intStrTable(TEST_CAPACITY);
    EXPECT_TRUE(intStrTable.put(1, "one"));
    EXPECT_EQ(*intStrTable.get(1), "one");
    intStrTable.remove(1);

    ChainingHash<string, int> strIntTable(TEST_CAPACITY);
    EXPECT_TRUE(strIntTable.put("key", 42));
    EXPECT_EQ(*strIntTable.get("key"), 42);
    strIntTable.remove("key");

    ChainingHash<string, string> strStrTable(TEST_CAPACITY);
    EXPECT_TRUE(strStrTable.put("key", "value"));
    EXPECT_EQ(*strStrTable.get("key"), "value");
    strStrTable.remove("key");

    ChainingHash<int, int> collisionTable(3);
    collisionTable.put(1, 100);
    collisionTable.put(4, 400);
    collisionTable.put(7, 700);

    EXPECT_EQ(*collisionTable.get(1), 100);
    EXPECT_EQ(*collisionTable.get(4), 400);
    EXPECT_EQ(*collisionTable.get(7), 700);

    collisionTable.remove(4);
    EXPECT_EQ(collisionTable.get(4), nullptr);
}


// ------------------ Open Addressing Hash Map ------------------------------

class OpenAddressingTest : public ::testing::Test {
protected:
    OpenAddrHash<int, int> oah{5};
};

TEST_F(OpenAddressingTest, EmptyTableOperations) {
    EXPECT_FALSE(oah.get(1));
    EXPECT_NO_THROW(oah.remove(1));
}

TEST_F(OpenAddressingTest, BasicPutAndGet) {
    OpenAddrHash<string, int> oah(10);

    EXPECT_TRUE(oah.put("apple", 100));

    HashEntry<string, int>* entry = oah.get("apple");

    ASSERT_NE(entry, nullptr);
    EXPECT_EQ(entry->key, "apple");
    EXPECT_EQ(entry->value, 100);
    EXPECT_EQ(entry->status, HashStatus::TAKEN);
}

TEST_F(OpenAddressingTest, OverflowTest) {
    OpenAddrHash<int, int> oah(3);
    oah.put(1, 100);
    oah.put(2, 200);
    oah.put(3, 300);
    {
        OutputRedirect redirect;
        oah.put(4, 400);
        string output = redirect.getOutput();
        EXPECT_EQ(output, "Хеш-таблица переполнена\n");
    }
}

TEST_F(OpenAddressingTest, GetNonExistent) {
    OpenAddrHash<string, int> oah(10);
    oah.put("apple", 100);

    HashEntry<string, int>* entry = oah.get("banana");
    EXPECT_EQ(entry, nullptr);
}

TEST_F(OpenAddressingTest, UpdateValue) {
    OpenAddrHash<string, string> oah;
    oah.put("apple", "100");
    oah.put("apple", "200");

    HashEntry<string, string>* entry = oah.get("apple");
    ASSERT_NE(entry, nullptr);
    EXPECT_EQ(entry->value, "200");
}

TEST_F(OpenAddressingTest, CollisionsTests) {
    OpenAddrHash<int, string> oah(5);

    EXPECT_TRUE(oah.put(0, "zero"));
    EXPECT_TRUE(oah.put(5, "five"));
    EXPECT_TRUE(oah.put(10, "ten"));

    HashEntry<int, string>* entry0 = oah.get(0);
    ASSERT_NE(entry0, nullptr);
    EXPECT_EQ(entry0->value, "zero");

    HashEntry<int, string>* entry5 = oah.get(5);
    ASSERT_NE(entry5, nullptr);
    EXPECT_EQ(entry5->value, "five");

    HashEntry<int, string>* entry10 = oah.get(10);
    ASSERT_NE(entry10, nullptr);
    EXPECT_EQ(entry10->value, "ten");

    HashEntry<int, string>* entry15 = oah.get(15);
    EXPECT_EQ(entry15, nullptr);
}

TEST_F(OpenAddressingTest, PutIntoDeletedSlot) {
    OpenAddrHash<string, string> oah(3);

    oah.put("hello", "goodbye");
    oah.put("smth", "testing");
    oah.put("active", "lazy");
    oah.remove("smth");

    auto* entry = oah.get("smth");
    EXPECT_FALSE(entry);

    oah.put("epic", "comeback");
    entry = oah.get("epic");
    EXPECT_TRUE(entry);
}

TEST_F(OpenAddressingTest, PrintTest) {
    OpenAddrHash<int, string> oah(5);

    EXPECT_NO_THROW(oah.print());

    oah.put(1, "one");
    oah.put(2, "two");
    EXPECT_NO_THROW(oah.print());

    oah.remove(1);
    EXPECT_NO_THROW(oah.print());
}

// Main function for running tests
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}