#define BOOST_TEST_MODULE BoostTests

#include <cmath>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <boost/test/unit_test.hpp>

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


BOOST_AUTO_TEST_SUITE(StackTests)

BOOST_AUTO_TEST_CASE(PushPopTest) {
    Stack st;
    st.push("10");
    st.push("777");
    st.push("smth");

    BOOST_CHECK_EQUAL(st.top(), "smth");
    BOOST_CHECK_EQUAL(st.pop(), "smth");
    BOOST_CHECK_EQUAL(st.pop(), "777");
}

BOOST_AUTO_TEST_CASE(PrintTest) {
    Stack st;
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

    BOOST_CHECK_EQUAL(output, expected);
}

BOOST_AUTO_TEST_SUITE_END()


// ---------------------- ARRAY -------------------------


BOOST_AUTO_TEST_SUITE(ArrayTests)

BOOST_AUTO_TEST_CASE(PushBackDeleteTest) {
    Array arr;
    arr.pushBack("1");
    arr.pushBack("2");
    arr.pushBack("3");
    arr.pushBack("4");

    BOOST_CHECK(arr.pushBack("5"));
    BOOST_CHECK_EQUAL(arr.length(), 5);

    arr.deleteByIndex(1);
    BOOST_CHECK_EQUAL(arr.length(), 4);
    BOOST_CHECK(!arr.deleteByIndex(5));
}

BOOST_AUTO_TEST_CASE(DoubleCapacityTest) {
    Array arr(3);
    arr.pushBack("1");
    arr.pushBack("2");
    arr.pushBack("3");

    BOOST_CHECK_LE(arr.length(), arr.cap());

    arr.pushBack("4");
    arr.pushBack("5");

    BOOST_CHECK_LE(arr.length(), arr.cap());
}

BOOST_AUTO_TEST_CASE(PushByIndexTest) {
    Array arr(5);
    OutputRedirect redirect;
    arr.pushBack("1");
    arr.pushBack("2");

    BOOST_CHECK(!arr.pushByIndex("3", 3));
    BOOST_CHECK(arr.pushByIndex("3", 1));

    arr.pushBack("4");
    arr.pushByIndex("5", 0);
    BOOST_CHECK_LE(arr.length(), arr.cap());
}

BOOST_AUTO_TEST_CASE(IndexTests) {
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
        BOOST_CHECK_EQUAL(output, expected);
    }

    BOOST_CHECK_EQUAL(arr.getByIndex(2), "3");
    BOOST_CHECK_EQUAL(arr.getByIndex(5), "");
    BOOST_CHECK(!arr.swapByIndex("???", 10));
}

BOOST_AUTO_TEST_SUITE_END()


// ------------------ QUEUE -----------------------------


BOOST_AUTO_TEST_SUITE(QueueTests)

BOOST_AUTO_TEST_CASE(EnqueueDequeueTests) {
    Queue q;
    q.enqueue("hello");
    q.enqueue("hi");
    q.enqueue("welcome");

    {
        OutputRedirect redirect;
        q.print();
        string output = redirect.getOutput();
        string expected = "hello hi welcome \n";
        BOOST_CHECK_EQUAL(output, expected);
    }

    {
        OutputRedirect redirect;
        q.dequeue();
        q.enqueue("wassup");
        q.print();
        string output = redirect.getOutput();
        string expected = "hi welcome wassup \n";
        BOOST_CHECK_EQUAL(output, expected);
    }
}

BOOST_AUTO_TEST_CASE(EmptyQueueTests) {
    Queue q;
    q.enqueue("seeya");
    BOOST_CHECK_EQUAL(q.length(), 1);

    q.dequeue();

    {
        OutputRedirect redirect;
        q.print();
        string output = redirect.getOutput();
        string expected = "Очередь пустая\n";
        BOOST_CHECK_EQUAL(output, expected);
    }
}

BOOST_AUTO_TEST_SUITE_END()


// ------------------ SINGLY LINKED LIST -----------------------------


BOOST_AUTO_TEST_SUITE(SLLTests)

BOOST_AUTO_TEST_CASE(InsertAtHeadTailTest) {
    SinglyLinkedList sll;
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
        BOOST_CHECK_EQUAL(output, expected);
    }
}

BOOST_AUTO_TEST_CASE(InsertBeforeTests) {
    SinglyLinkedList sll;
    {
        OutputRedirect redirect;
        sll.insertBefore("1", "2");
        string output = redirect.getOutput();
        string expected = "Список пустой, вставка невозможна\n";
        BOOST_CHECK_EQUAL(output, expected);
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
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        sll.insertBefore("10", "20");
        output = redirect.getOutput();
        expected = "Заданное значение 10 не найдено\n";
        BOOST_CHECK_EQUAL(output, expected);
    }
}

BOOST_AUTO_TEST_CASE(InsertAfterTests) {
    SinglyLinkedList sll;
    {
        OutputRedirect redirect;
        sll.insertAfter("1", "2");
        string output = redirect.getOutput();
        string expected = "Список пустой, вставка невозможна\n";
        BOOST_CHECK_EQUAL(output, expected);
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
        BOOST_CHECK_EQUAL(output, expected);
    }
}

BOOST_AUTO_TEST_CASE(DeleteTests) {
    SinglyLinkedList sll;
    {
        OutputRedirect redirect;
        sll.deleteHead();
        string output = redirect.getOutput();
        string expected = "Список пуст\n";
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        sll.deleteTail();
        output = redirect.getOutput();
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        sll.deleteBefore("2");
        output = redirect.getOutput();
        expected = "Недостаточно элементов для удаления\n";
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        sll.deleteAfter("2");
        output = redirect.getOutput();
        expected = "Список пустой, удаление невозможно\n";
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        sll.deleteByValue("2");
        output = redirect.getOutput();
        BOOST_CHECK_EQUAL(output, "");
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
        BOOST_CHECK_EQUAL(output, expected);
    }
}

BOOST_AUTO_TEST_CASE(SearchTests) {
    SinglyLinkedList sll;

    int foundElement = sll.searchByValue("1");
    BOOST_CHECK_EQUAL(foundElement, -1);

    sll.insertAtTail("2");
    sll.insertAtTail("3");
    sll.insertAtTail("4");
    foundElement = sll.searchByValue("4");
    BOOST_CHECK_EQUAL(foundElement, 2);

    foundElement = sll.searchByValue("10");
    BOOST_CHECK_EQUAL(foundElement, -1);
}

BOOST_AUTO_TEST_SUITE_END()


// ------------------ DOUBLY LINKED LIST -----------------------------


BOOST_AUTO_TEST_SUITE(DLLTests)

BOOST_AUTO_TEST_CASE(EmptyListOperations) {
    DoublyLinkedList dll;

    BOOST_CHECK_EQUAL(dll.searchByValue("A"), -1);
    BOOST_CHECK_NO_THROW(dll.print());
    BOOST_CHECK_NO_THROW(dll.printReverse());

    BOOST_CHECK_NO_THROW(dll.deleteHead());
    BOOST_CHECK_NO_THROW(dll.deleteTail());
    BOOST_CHECK_NO_THROW(dll.deleteByValue("A"));
    BOOST_CHECK_NO_THROW(dll.deleteBefore("A"));
    BOOST_CHECK_NO_THROW(dll.deleteAfter("A"));
}

BOOST_AUTO_TEST_CASE(InsertHeadAndTail) {
    DoublyLinkedList dll;

    dll.insertAtHead("B");
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 0);

    dll.insertAtHead("A");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 1);

    dll.insertAtTail("C");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), 2);

    dll.insertAtTail("D");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), 2);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 3);
}

BOOST_AUTO_TEST_CASE(InsertBeforeAndAfter) {
    DoublyLinkedList dll;
    dll.insertAtTail("A");
    dll.insertAtTail("C");
    dll.insertAtTail("D");

    // Вставка в середину
    dll.insertAfter("A", "B");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), 2);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 3);

    // Вставка после хвоста
    dll.insertAfter("D", "E");
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 3);
    BOOST_CHECK_EQUAL(dll.searchByValue("E"), 4);

    // Вставка до головы
    dll.insertBefore("A", "Z");
    BOOST_CHECK_EQUAL(dll.searchByValue("Z"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 1);

    // Вставка до элемента в середине
    dll.insertBefore("C", "X");
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 2);
    BOOST_CHECK_EQUAL(dll.searchByValue("X"), 3);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), 4);

    dll.insertBefore("NonExistent", "W");
    dll.insertAfter("NonExistent", "W");

    BOOST_CHECK_EQUAL(dll.searchByValue("W"), -1);
    BOOST_CHECK_EQUAL(dll.searchByValue("X"), 3);
}

BOOST_AUTO_TEST_CASE(DeleteHeadAndTail) {
    DoublyLinkedList dll;
    dll.insertAtTail("A");
    dll.insertAtTail("B");
    dll.insertAtTail("C");

    dll.deleteHead();
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), -1);

    dll.deleteTail();
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), -1);

    dll.deleteHead();
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), -1);
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), -1);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), -1);


    BOOST_CHECK_NO_THROW(dll.deleteHead());
    BOOST_CHECK_NO_THROW(dll.deleteTail());
}

BOOST_AUTO_TEST_CASE(DeleteByValue) {
    DoublyLinkedList dll;
    dll.insertAtTail("A");
    dll.insertAtTail("B");
    dll.insertAtTail("C");
    dll.insertAtTail("D");
    dll.insertAtTail("E");

    dll.deleteByValue("C");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 2);
    BOOST_CHECK_EQUAL(dll.searchByValue("E"), 3);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), -1);

    dll.deleteByValue("A");
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("E"), 2);
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), -1);

    dll.deleteByValue("E");
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("E"), -1);

    dll.deleteByValue("Z");
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 1);
}

BOOST_AUTO_TEST_CASE(DeleteBeforeAndAfter) {
    DoublyLinkedList dll;
    dll.insertAtTail("A");
    dll.insertAtTail("B");
    dll.insertAtTail("C");
    dll.insertAtTail("D");
    dll.insertAtTail("E");

    dll.deleteAfter("B");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 2);
    BOOST_CHECK_EQUAL(dll.searchByValue("E"), 3);
    BOOST_CHECK_EQUAL(dll.searchByValue("C"), -1);

    dll.deleteAfter("D");
    BOOST_CHECK_EQUAL(dll.searchByValue("E"), -1);
    
    dll.deleteBefore("D");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), 1);
    BOOST_CHECK_EQUAL(dll.searchByValue("B"), -1);

    BOOST_CHECK_NO_THROW(dll.deleteBefore("A"));
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);

    dll.deleteAfter("A");
    BOOST_CHECK_EQUAL(dll.searchByValue("A"), 0);
    BOOST_CHECK_EQUAL(dll.searchByValue("D"), -1);
}

BOOST_AUTO_TEST_CASE(PrintTests) {
    DoublyLinkedList dll;
    dll.insertAtTail("1");
    dll.insertAtTail("2");
    dll.insertAtTail("3");
    dll.insertAtTail("4");

    {
        OutputRedirect redirect;
        dll.print();
        string output = redirect.getOutput();
        string expected = "1 2 3 4 \n";
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        dll.printReverse();
        output = redirect.getOutput();
        expected = "4 3 2 1 \n";
        BOOST_CHECK_EQUAL(output, expected);
    }
}

BOOST_AUTO_TEST_SUITE_END()


// ------------------ FULL BINARY TREE ------------------------------


BOOST_AUTO_TEST_SUITE(BinaryTreeTests)

BOOST_AUTO_TEST_CASE(InsertTests) {
    Tree fbt;

    BOOST_CHECK(fbt.insertNode(15));
    fbt.insertNode(10);
    fbt.insertNode(25);
    fbt.insertNode(13);
    fbt.insertNode(20);
    {
        OutputRedirect redirect;
        fbt.preOrder();
        string output = redirect.getOutput();
        string expected = "15 10 13 25 20 \n";
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        fbt.inOrder();
        output = redirect.getOutput();
        expected = "10 13 15 20 25 \n";
        BOOST_CHECK_EQUAL(output, expected);

        redirect.clear();
        fbt.postOrder();
        output = redirect.getOutput();
        expected = "13 10 20 25 15 \n";
        BOOST_CHECK_EQUAL(output, expected);
    }

    BOOST_CHECK(!fbt.insertNode(20));
}

BOOST_AUTO_TEST_CASE(SearchIsFullTests) {
    Tree fbt;
    fbt.insertNode(27);
    fbt.insertNode(20);
    fbt.insertNode(35);
    fbt.insertNode(14);
    fbt.insertNode(26);
    fbt.insertNode(30);
    fbt.insertNode(44);

    BOOST_CHECK(fbt.isFullBinary());
    fbt.insertNode(29);
    BOOST_CHECK(!fbt.isFullBinary());

    BOOST_CHECK(fbt.searchNode(20));
    BOOST_CHECK(!fbt.searchNode(100));

}

BOOST_AUTO_TEST_SUITE_END()


// ------------------ Chaining Hash Map ------------------------------


BOOST_AUTO_TEST_SUITE(ChainingHashTests)

BOOST_AUTO_TEST_CASE(PutTest) {
    ChainingHash<int, string> ch;

    BOOST_CHECK(ch.put(1, "one"));
    ch.put(2, "two");
    ch.put(3, "three");

    BOOST_CHECK(ch.put(2, "update"));
}

BOOST_AUTO_TEST_CASE(GetTest) {
    ChainingHash<int, string> ch;
    BOOST_TEST(ch.get(1) == nullptr);

    ch.put(1, "one");
    string* val = ch.get(1);
    BOOST_CHECK(val);
}

BOOST_AUTO_TEST_CASE(RemoveTest) {
    ChainingHash<int, string> ch(3);
    ch.put(1, "one");
    ch.put(11, "eleven");
    ch.put(21, "twenty_one");

    ch.remove(11);
    BOOST_TEST(ch.get(1) != nullptr);
    BOOST_TEST(ch.get(11) == nullptr);
    BOOST_TEST(ch.get(21) != nullptr);

    ch.remove(1);
    BOOST_TEST(ch.get(1) == nullptr);
    BOOST_TEST(ch.get(21) != nullptr);

    ch.remove(21);
    BOOST_TEST(ch.get(21) == nullptr);
}

BOOST_AUTO_TEST_CASE(DifferentTypesTest) {
    ChainingHash<int, int> intHash;
    intHash.put(1, 100);
    int* intValue = intHash.get(1);
    BOOST_REQUIRE(intValue != nullptr);
    BOOST_TEST(*intValue == 100);

    ChainingHash<int, string> intStringHash;
    intStringHash.put(1, "test");
    string* stringValue = intStringHash.get(1);
    BOOST_REQUIRE(stringValue != nullptr);
    BOOST_TEST(*stringValue == "test");

    ChainingHash<string, int> stringIntHash;
    stringIntHash.put("key1", 42);
    int* stringIntValue = stringIntHash.get("key1");
    BOOST_REQUIRE(stringIntValue != nullptr);
    BOOST_TEST(*stringIntValue == 42);

    ChainingHash<string, string> stringStringHash;
    stringStringHash.put("key1", "value1");
    string* stringStringValue = stringStringHash.get("key1");
    BOOST_REQUIRE(stringStringValue != nullptr);
    BOOST_TEST(*stringStringValue == "value1");
}

BOOST_AUTO_TEST_CASE(PrintTest) {
    ChainingHash<int, string> oah;
    BOOST_CHECK_NO_THROW(oah.print());

    oah.put(1, "one");
    oah.put(2, "two");
    BOOST_CHECK_NO_THROW(oah.print());

    ChainingHash<int, string> smallTable(3);
    smallTable.put(1, "one");
    smallTable.put(4, "four");
    smallTable.put(7, "seven");
    BOOST_CHECK_NO_THROW(smallTable.print());
}

BOOST_AUTO_TEST_CASE(AdditionalTests) {
    {
        ChainingHash<int, int> defaultTable;
        ChainingHash<int, int> customTable(20);
    }
    const int TEST_CAPACITY = 5;

    ChainingHash<int, int> intTable(TEST_CAPACITY);
    BOOST_TEST(intTable.put(1, 10) == true);
    BOOST_TEST(intTable.put(2, 20) == true);
    BOOST_TEST(*intTable.get(1) == 10);
    BOOST_TEST(intTable.put(1, 100) == true);
    BOOST_TEST(*intTable.get(1) == 100);

    intTable.remove(1);
    BOOST_TEST(intTable.get(1) == nullptr);

    ChainingHash<int, string> intStrTable(TEST_CAPACITY);
    BOOST_TEST(intStrTable.put(1, "one") == true);
    BOOST_TEST(*intStrTable.get(1) == "one");
    intStrTable.remove(1);

    ChainingHash<string, int> strIntTable(TEST_CAPACITY);
    BOOST_TEST(strIntTable.put("key", 42) == true);
    BOOST_TEST(*strIntTable.get("key") == 42);
    strIntTable.remove("key");

    ChainingHash<string, string> strStrTable(TEST_CAPACITY);
    BOOST_TEST(strStrTable.put("key", "value") == true);
    BOOST_TEST(*strStrTable.get("key") == "value");
    strStrTable.remove("key");

    ChainingHash<int, int> collisionTable(3);
    collisionTable.put(1, 100);
    collisionTable.put(4, 400);
    collisionTable.put(7, 700);

    BOOST_CHECK_EQUAL(*collisionTable.get(1), 100);
    BOOST_CHECK_EQUAL(*collisionTable.get(4), 400);
    BOOST_CHECK_EQUAL(*collisionTable.get(7), 700);

    collisionTable.remove(4);
    BOOST_TEST(collisionTable.get(4) == nullptr);
}

BOOST_AUTO_TEST_SUITE_END()


// ------------------ Open Addressing Hash Map ------------------------------


BOOST_AUTO_TEST_SUITE(OpenAddressingTests)

BOOST_AUTO_TEST_CASE(EmptyTableOperations) {
    OpenAddrHash<int, int> oah(5);

    BOOST_CHECK(!oah.get(1));
    BOOST_CHECK_NO_THROW(oah.remove(1));
}

// BOOST_AUTO_TEST_CASE(ConstructorCoverageTest) {
//     HashEntry<int, int> he_ii(1, 1);
//     BOOST_CHECK_EQUAL(he_ii.key, 1);
//
//     HashEntry<int, string> he_is(2, "test");
//     BOOST_CHECK_EQUAL(he_is.key, 2);
//
//     HashEntry<string, int> he_si("test", 3);
//     BOOST_CHECK_EQUAL(he_si.key, "test");
//
//     HashEntry<string, string> he_ss("test2", "test3");
//     BOOST_CHECK_EQUAL(he_ss.key, "test2");
// }

BOOST_AUTO_TEST_CASE(BasicPutAndGet) {
    OpenAddrHash<string, int> oah(10);

    BOOST_CHECK(oah.put("apple", 100));

    HashEntry<string, int>* entry = oah.get("apple");

    BOOST_REQUIRE_NE(entry, nullptr);
    BOOST_CHECK_EQUAL(entry->key, "apple");
    BOOST_CHECK_EQUAL(entry->value, 100);
    BOOST_CHECK(entry->status == HashStatus::TAKEN);
}

BOOST_AUTO_TEST_CASE(OverflowTest) {
    OpenAddrHash<int, int> oah(3);
    oah.put(1, 100);
    oah.put(2, 200);
    oah.put(3, 300);
    {
        OutputRedirect redirect;
        oah.put(4, 400);
        string output = redirect.getOutput();
        BOOST_CHECK_EQUAL(output, "Хеш-таблица переполнена\n");
    }
}

BOOST_AUTO_TEST_CASE(GetNonExistent) {
    OpenAddrHash<string, int> oah(10);
    oah.put("apple", 100);

    HashEntry<string, int>* entry = oah.get("banana");
    BOOST_CHECK(entry == nullptr);
}

BOOST_AUTO_TEST_CASE(UpdateValue) {
    OpenAddrHash<string, string> oah;
    oah.put("apple", "100");
    oah.put("apple", "200");

    HashEntry<string, string>* entry = oah.get("apple");
    BOOST_REQUIRE_NE(entry, nullptr);
    BOOST_CHECK_EQUAL(entry->value, "200");
}

BOOST_AUTO_TEST_CASE(CollisionsTests) {
    OpenAddrHash<int, string> oah(5);

    BOOST_CHECK(oah.put(0, "zero"));
    BOOST_CHECK(oah.put(5, "five"));
    BOOST_CHECK(oah.put(10, "ten"));

    HashEntry<int, string>* entry0 = oah.get(0);
    BOOST_REQUIRE_NE(entry0, nullptr);
    BOOST_CHECK_EQUAL(entry0->value, "zero");

    HashEntry<int, string>* entry5 = oah.get(5);
    BOOST_REQUIRE_NE(entry5, nullptr);
    BOOST_CHECK_EQUAL(entry5->value, "five");

    HashEntry<int, string>* entry10 = oah.get(10);
    BOOST_REQUIRE_NE(entry10, nullptr);
    BOOST_CHECK_EQUAL(entry10->value, "ten");

    HashEntry<int, string>* entry15 = oah.get(15);
    BOOST_CHECK(entry15 == nullptr);
}

BOOST_AUTO_TEST_CASE(PutIntoDeletedSlot) {
    OpenAddrHash<string, string> oah(3);

    oah.put("hello", "goodbye");
    oah.put("smth", "testing");
    oah.put("active", "lazy");
    oah.remove("smth");

    auto* entry = oah.get("smth");
    BOOST_CHECK(!entry);

    oah.put("epic", "comeback");
    entry = oah.get("epic");
    BOOST_CHECK(entry);
}

BOOST_AUTO_TEST_CASE(PrintTest) {
    OpenAddrHash<int, string> oah(5);
    
    BOOST_CHECK_NO_THROW(oah.print());
    
    oah.put(1, "one");
    oah.put(2, "two");
    BOOST_CHECK_NO_THROW(oah.print());
    
    oah.remove(1);
    BOOST_CHECK_NO_THROW(oah.print());
}

BOOST_AUTO_TEST_SUITE_END()
