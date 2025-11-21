#define CATCH_CONFIG_MAIN
#include <cmath>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <catch2/catch_all.hpp>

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

TEST_CASE("Stack Tests", "[stack]") {
    SECTION("PushPopTest") {
        Stack st;
        st.push("10");
        st.push("777");
        st.push("smth");

        REQUIRE(st.top() == "smth");
        REQUIRE(st.pop() == "smth");
        REQUIRE(st.pop() == "777");
    }

    SECTION("PrintTest") {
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

        REQUIRE(output == expected);
    }
}


// ---------------------- ARRAY -------------------------

TEST_CASE("Array Tests", "[array]") {
    SECTION("PushBackDeleteTest") {
        Array arr;
        arr.pushBack("1");
        arr.pushBack("2");
        arr.pushBack("3");
        arr.pushBack("4");

        REQUIRE(arr.pushBack("5"));
        REQUIRE(arr.length() == 5);

        arr.deleteByIndex(1);
        REQUIRE(arr.length() == 4);
        REQUIRE_FALSE(arr.deleteByIndex(5));
    }

    SECTION("DoubleCapacityTest") {
        Array arr(3);
        arr.pushBack("1");
        arr.pushBack("2");
        arr.pushBack("3");

        REQUIRE(arr.length() <= arr.cap());

        arr.pushBack("4");
        arr.pushBack("5");

        REQUIRE(arr.length() <= arr.cap());
    }

    SECTION("PushByIndexTest") {
        Array arr(5);
        OutputRedirect redirect;
        arr.pushBack("1");
        arr.pushBack("2");

        REQUIRE_FALSE(arr.pushByIndex("3", 3));
        REQUIRE(arr.pushByIndex("3", 1));

        arr.pushBack("4");
        arr.pushByIndex("5", 0);
        REQUIRE(arr.length() <= arr.cap());
    }

    SECTION("IndexTests") {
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
            REQUIRE(output == expected);
        }

        REQUIRE(arr.getByIndex(2) == "3");
        REQUIRE(arr.getByIndex(5) == "");
        REQUIRE_FALSE(arr.swapByIndex("???", 10));
    }
}


// ------------------ QUEUE -----------------------------

TEST_CASE("Queue Tests", "[queue]") {
    SECTION("EnqueueDequeueTests") {
        Queue q;
        q.enqueue("hello");
        q.enqueue("hi");
        q.enqueue("welcome");

        {
            OutputRedirect redirect;
            q.print();
            string output = redirect.getOutput();
            string expected = "hello hi welcome \n";
            REQUIRE(output == expected);
        }

        {
            OutputRedirect redirect;
            q.dequeue();
            q.enqueue("wassup");
            q.print();
            string output = redirect.getOutput();
            string expected = "hi welcome wassup \n";
            REQUIRE(output == expected);
        }
    }

    SECTION("EmptyQueueTests") {
        Queue q;
        q.enqueue("seeya");
        REQUIRE(q.length() == 1);

        q.dequeue();

        {
            OutputRedirect redirect;
            q.print();
            string output = redirect.getOutput();
            string expected = "Очередь пустая\n";
            REQUIRE(output == expected);
        }
    }
}


// ------------------ SINGLY LINKED LIST -----------------------------

TEST_CASE("Singly Linked List Tests", "[sll]") {
    SECTION("InsertAtHeadTailTest") {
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
            REQUIRE(output == expected);
        }
    }

    SECTION("InsertBeforeTests") {
        SinglyLinkedList sll;
        {
            OutputRedirect redirect;
            sll.insertBefore("1", "2");
            string output = redirect.getOutput();
            string expected = "Список пустой, вставка невозможна\n";
            REQUIRE(output == expected);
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
            REQUIRE(output == expected);

            redirect.clear();
            sll.insertBefore("10", "20");
            output = redirect.getOutput();
            expected = "Заданное значение 10 не найдено\n";
            REQUIRE(output == expected);
        }
    }

    SECTION("InsertAfterTests") {
        SinglyLinkedList sll;
        {
            OutputRedirect redirect;
            sll.insertAfter("1", "2");
            string output = redirect.getOutput();
            string expected = "Список пустой, вставка невозможна\n";
            REQUIRE(output == expected);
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
            REQUIRE(output == expected);
        }
    }

    SECTION("DeleteTests") {
        SinglyLinkedList sll;
        {
            OutputRedirect redirect;
            sll.deleteHead();
            string output = redirect.getOutput();
            string expected = "Список пуст\n";
            REQUIRE(output == expected);

            redirect.clear();
            sll.deleteTail();
            output = redirect.getOutput();
            REQUIRE(output == expected);

            redirect.clear();
            sll.deleteBefore("2");
            output = redirect.getOutput();
            expected = "Недостаточно элементов для удаления\n";
            REQUIRE(output == expected);

            redirect.clear();
            sll.deleteAfter("2");
            output = redirect.getOutput();
            expected = "Список пустой, удаление невозможно\n";
            REQUIRE(output == expected);

            redirect.clear();
            sll.deleteByValue("2");
            output = redirect.getOutput();
            REQUIRE(output == "");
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
            REQUIRE(output == expected);
        }
    }

    SECTION("SearchTests") {
        SinglyLinkedList sll;

        int foundElement = sll.searchByValue("1");
        REQUIRE(foundElement == -1);

        sll.insertAtTail("2");
        sll.insertAtTail("3");
        sll.insertAtTail("4");
        foundElement = sll.searchByValue("4");
        REQUIRE(foundElement == 2);

        foundElement = sll.searchByValue("10");
        REQUIRE(foundElement == -1);
    }
}


// ------------------ DOUBLY LINKED LIST -----------------------------

TEST_CASE("Doubly Linked List Tests", "[dll]") {
    SECTION("EmptyListOperations") {
        DoublyLinkedList dll;

        REQUIRE(dll.searchByValue("A") == -1);
        REQUIRE_NOTHROW(dll.print());
        REQUIRE_NOTHROW(dll.printReverse());

        REQUIRE_NOTHROW(dll.deleteHead());
        REQUIRE_NOTHROW(dll.deleteTail());
        REQUIRE_NOTHROW(dll.deleteByValue("A"));
        REQUIRE_NOTHROW(dll.deleteBefore("A"));
        REQUIRE_NOTHROW(dll.deleteAfter("A"));
    }

    SECTION("InsertHeadAndTail") {
        DoublyLinkedList dll;

        dll.insertAtHead("B");
        REQUIRE(dll.searchByValue("B") == 0);

        dll.insertAtHead("A");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("B") == 1);

        dll.insertAtTail("C");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("B") == 1);
        REQUIRE(dll.searchByValue("C") == 2);

        dll.insertAtTail("D");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("B") == 1);
        REQUIRE(dll.searchByValue("C") == 2);
        REQUIRE(dll.searchByValue("D") == 3);
    }

    SECTION("InsertBeforeAndAfter") {
        DoublyLinkedList dll;
        dll.insertAtTail("A");
        dll.insertAtTail("C");
        dll.insertAtTail("D");

        // Вставка в середину
        dll.insertAfter("A", "B");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("B") == 1);
        REQUIRE(dll.searchByValue("C") == 2);
        REQUIRE(dll.searchByValue("D") == 3);

        // Вставка после хвоста
        dll.insertAfter("D", "E");
        REQUIRE(dll.searchByValue("D") == 3);
        REQUIRE(dll.searchByValue("E") == 4);

        // Вставка до головы
        dll.insertBefore("A", "Z");
        REQUIRE(dll.searchByValue("Z") == 0);
        REQUIRE(dll.searchByValue("A") == 1);

        // Вставка до элемента в середине
        dll.insertBefore("C", "X");
        REQUIRE(dll.searchByValue("B") == 2);
        REQUIRE(dll.searchByValue("X") == 3);
        REQUIRE(dll.searchByValue("C") == 4);

        dll.insertBefore("NonExistent", "W");
        dll.insertAfter("NonExistent", "W");

        REQUIRE(dll.searchByValue("W") == -1);
        REQUIRE(dll.searchByValue("X") == 3);
    }

    SECTION("DeleteHeadAndTail") {
        DoublyLinkedList dll;
        dll.insertAtTail("A");
        dll.insertAtTail("B");
        dll.insertAtTail("C");

        dll.deleteHead();
        REQUIRE(dll.searchByValue("B") == 0);
        REQUIRE(dll.searchByValue("C") == 1);
        REQUIRE(dll.searchByValue("A") == -1);

        dll.deleteTail();
        REQUIRE(dll.searchByValue("B") == 0);
        REQUIRE(dll.searchByValue("C") == -1);

        dll.deleteHead();
        REQUIRE(dll.searchByValue("B") == -1);
        REQUIRE(dll.searchByValue("A") == -1);
        REQUIRE(dll.searchByValue("C") == -1);

        REQUIRE_NOTHROW(dll.deleteHead());
        REQUIRE_NOTHROW(dll.deleteTail());
    }

    SECTION("DeleteByValue") {
        DoublyLinkedList dll;
        dll.insertAtTail("A");
        dll.insertAtTail("B");
        dll.insertAtTail("C");
        dll.insertAtTail("D");
        dll.insertAtTail("E");

        dll.deleteByValue("C");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("B") == 1);
        REQUIRE(dll.searchByValue("D") == 2);
        REQUIRE(dll.searchByValue("E") == 3);
        REQUIRE(dll.searchByValue("C") == -1);

        dll.deleteByValue("A");
        REQUIRE(dll.searchByValue("B") == 0);
        REQUIRE(dll.searchByValue("D") == 1);
        REQUIRE(dll.searchByValue("E") == 2);
        REQUIRE(dll.searchByValue("A") == -1);

        dll.deleteByValue("E");
        REQUIRE(dll.searchByValue("B") == 0);
        REQUIRE(dll.searchByValue("D") == 1);
        REQUIRE(dll.searchByValue("E") == -1);

        dll.deleteByValue("Z");
        REQUIRE(dll.searchByValue("B") == 0);
        REQUIRE(dll.searchByValue("D") == 1);
    }

    SECTION("DeleteBeforeAndAfter") {
        DoublyLinkedList dll;
        dll.insertAtTail("A");
        dll.insertAtTail("B");
        dll.insertAtTail("C");
        dll.insertAtTail("D");
        dll.insertAtTail("E");

        dll.deleteAfter("B");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("B") == 1);
        REQUIRE(dll.searchByValue("D") == 2);
        REQUIRE(dll.searchByValue("E") == 3);
        REQUIRE(dll.searchByValue("C") == -1);

        dll.deleteAfter("D");
        REQUIRE(dll.searchByValue("E") == -1);

        dll.deleteBefore("D");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("D") == 1);
        REQUIRE(dll.searchByValue("B") == -1);

        REQUIRE_NOTHROW(dll.deleteBefore("A"));
        REQUIRE(dll.searchByValue("A") == 0);

        dll.deleteAfter("A");
        REQUIRE(dll.searchByValue("A") == 0);
        REQUIRE(dll.searchByValue("D") == -1);
    }

    SECTION("PrintTests") {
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
            REQUIRE(output == expected);

            redirect.clear();
            dll.printReverse();
            output = redirect.getOutput();
            expected = "4 3 2 1 \n";
            REQUIRE(output == expected);
        }
    }
}


// ------------------ FULL BINARY TREE ------------------------------

TEST_CASE("Binary Tree Tests", "[tree]") {
    SECTION("InsertTests") {
        Tree fbt;

        REQUIRE(fbt.insertNode(15));
        fbt.insertNode(10);
        fbt.insertNode(25);
        fbt.insertNode(13);
        fbt.insertNode(20);
        {
            OutputRedirect redirect;
            fbt.preOrder();
            string output = redirect.getOutput();
            string expected = "15 10 13 25 20 \n";
            REQUIRE(output == expected);

            redirect.clear();
            fbt.inOrder();
            output = redirect.getOutput();
            expected = "10 13 15 20 25 \n";
            REQUIRE(output == expected);

            redirect.clear();
            fbt.postOrder();
            output = redirect.getOutput();
            expected = "13 10 20 25 15 \n";
            REQUIRE(output == expected);
        }

        REQUIRE_FALSE(fbt.insertNode(20));
    }

    SECTION("SearchIsFullTests") {
        Tree fbt;
        fbt.insertNode(27);
        fbt.insertNode(20);
        fbt.insertNode(35);
        fbt.insertNode(14);
        fbt.insertNode(26);
        fbt.insertNode(30);
        fbt.insertNode(44);

        REQUIRE(fbt.isFullBinary());
        fbt.insertNode(29);
        REQUIRE_FALSE(fbt.isFullBinary());

        REQUIRE(fbt.searchNode(20));
        REQUIRE_FALSE(fbt.searchNode(100));
    }
}


// ------------------ Chaining Hash Map ------------------------------

TEST_CASE("Chaining Hash Tests", "[chaining_hash]") {
    SECTION("PutTest") {
        ChainingHash<int, string> ch;

        REQUIRE(ch.put(1, "one"));
        ch.put(2, "two");
        ch.put(3, "three");

        REQUIRE(ch.put(2, "update"));
    }

    SECTION("GetTest") {
        ChainingHash<int, string> ch;
        REQUIRE(ch.get(1) == nullptr);

        ch.put(1, "one");
        string* val = ch.get(1);
        REQUIRE(val);
    }

    SECTION("RemoveTest") {
        ChainingHash<int, string> ch(3);
        ch.put(1, "one");
        ch.put(11, "eleven");
        ch.put(21, "twenty_one");

        ch.remove(11);
        REQUIRE(ch.get(1) != nullptr);
        REQUIRE(ch.get(11) == nullptr);
        REQUIRE(ch.get(21) != nullptr);

        ch.remove(1);
        REQUIRE(ch.get(1) == nullptr);
        REQUIRE(ch.get(21) != nullptr);

        ch.remove(21);
        REQUIRE(ch.get(21) == nullptr);
    }

    SECTION("DifferentTypesTest") {
        ChainingHash<int, int> intHash;
        intHash.put(1, 100);
        int* intValue = intHash.get(1);
        REQUIRE(intValue != nullptr);
        REQUIRE(*intValue == 100);

        ChainingHash<int, string> intStringHash;
        intStringHash.put(1, "test");
        string* stringValue = intStringHash.get(1);
        REQUIRE(stringValue != nullptr);
        REQUIRE(*stringValue == "test");

        ChainingHash<string, int> stringIntHash;
        stringIntHash.put("key1", 42);
        int* stringIntValue = stringIntHash.get("key1");
        REQUIRE(stringIntValue != nullptr);
        REQUIRE(*stringIntValue == 42);

        ChainingHash<string, string> stringStringHash;
        stringStringHash.put("key1", "value1");
        string* stringStringValue = stringStringHash.get("key1");
        REQUIRE(stringStringValue != nullptr);
        REQUIRE(*stringStringValue == "value1");
    }

    SECTION("PrintTest") {
        ChainingHash<int, string> oah;
        REQUIRE_NOTHROW(oah.print());

        oah.put(1, "one");
        oah.put(2, "two");
        REQUIRE_NOTHROW(oah.print());

        ChainingHash<int, string> smallTable(3);
        smallTable.put(1, "one");
        smallTable.put(4, "four");
        smallTable.put(7, "seven");
        REQUIRE_NOTHROW(smallTable.print());
    }

    SECTION("AdditionalTests") {
        {
            ChainingHash<int, int> defaultTable;
            ChainingHash<int, int> customTable(20);
        }
        const int TEST_CAPACITY = 5;

        ChainingHash<int, int> intTable(TEST_CAPACITY);
        REQUIRE(intTable.put(1, 10) == true);
        REQUIRE(intTable.put(2, 20) == true);
        REQUIRE(*intTable.get(1) == 10);
        REQUIRE(intTable.put(1, 100) == true);
        REQUIRE(*intTable.get(1) == 100);

        intTable.remove(1);
        REQUIRE(intTable.get(1) == nullptr);

        ChainingHash<int, string> intStrTable(TEST_CAPACITY);
        REQUIRE(intStrTable.put(1, "one") == true);
        REQUIRE(*intStrTable.get(1) == "one");
        intStrTable.remove(1);

        ChainingHash<string, int> strIntTable(TEST_CAPACITY);
        REQUIRE(strIntTable.put("key", 42) == true);
        REQUIRE(*strIntTable.get("key") == 42);
        strIntTable.remove("key");

        ChainingHash<string, string> strStrTable(TEST_CAPACITY);
        REQUIRE(strStrTable.put("key", "value") == true);
        REQUIRE(*strStrTable.get("key") == "value");
        strStrTable.remove("key");

        ChainingHash<int, int> collisionTable(3);
        collisionTable.put(1, 100);
        collisionTable.put(4, 400);
        collisionTable.put(7, 700);

        REQUIRE(*collisionTable.get(1) == 100);
        REQUIRE(*collisionTable.get(4) == 400);
        REQUIRE(*collisionTable.get(7) == 700);

        collisionTable.remove(4);
        REQUIRE(collisionTable.get(4) == nullptr);
    }
}


// ------------------ Open Addressing Hash Map ------------------------------

TEST_CASE("Open Addressing Tests", "[open_addressing]") {
    SECTION("EmptyTableOperations") {
        OpenAddrHash<int, int> oah(5);

        REQUIRE(!oah.get(1));
        REQUIRE_NOTHROW(oah.remove(1));
    }

    SECTION("BasicPutAndGet") {
        OpenAddrHash<string, int> oah(10);

        REQUIRE(oah.put("apple", 100));

        HashEntry<string, int>* entry = oah.get("apple");

        REQUIRE(entry != nullptr);
        REQUIRE(entry->key == "apple");
        REQUIRE(entry->value == 100);
        REQUIRE(entry->status == HashStatus::TAKEN);
    }

    SECTION("OverflowTest") {
        OpenAddrHash<int, int> oah(3);
        oah.put(1, 100);
        oah.put(2, 200);
        oah.put(3, 300);
        {
            OutputRedirect redirect;
            oah.put(4, 400);
            string output = redirect.getOutput();
            REQUIRE(output == "Хеш-таблица переполнена\n");
        }
    }

    SECTION("GetNonExistent") {
        OpenAddrHash<string, int> oah(10);
        oah.put("apple", 100);

        HashEntry<string, int>* entry = oah.get("banana");
        REQUIRE(entry == nullptr);
    }

    SECTION("UpdateValue") {
        OpenAddrHash<string, string> oah;
        oah.put("apple", "100");
        oah.put("apple", "200");

        HashEntry<string, string>* entry = oah.get("apple");
        REQUIRE(entry != nullptr);
        REQUIRE(entry->value == "200");
    }

    SECTION("CollisionsTests") {
        OpenAddrHash<int, string> oah(5);

        REQUIRE(oah.put(0, "zero"));
        REQUIRE(oah.put(5, "five"));
        REQUIRE(oah.put(10, "ten"));

        HashEntry<int, string>* entry0 = oah.get(0);
        REQUIRE(entry0 != nullptr);
        REQUIRE(entry0->value == "zero");

        HashEntry<int, string>* entry5 = oah.get(5);
        REQUIRE(entry5 != nullptr);
        REQUIRE(entry5->value == "five");

        HashEntry<int, string>* entry10 = oah.get(10);
        REQUIRE(entry10 != nullptr);
        REQUIRE(entry10->value == "ten");

        HashEntry<int, string>* entry15 = oah.get(15);
        REQUIRE(entry15 == nullptr);
    }

    SECTION("PutIntoDeletedSlot") {
        OpenAddrHash<string, string> oah(3);

        oah.put("hello", "goodbye");
        oah.put("smth", "testing");
        oah.put("active", "lazy");
        oah.remove("smth");

        auto* entry = oah.get("smth");
        REQUIRE(!entry);

        oah.put("epic", "comeback");
        entry = oah.get("epic");
        REQUIRE(entry);
    }

    SECTION("PrintTest") {
        OpenAddrHash<int, string> oah(5);

        REQUIRE_NOTHROW(oah.print());

        oah.put(1, "one");
        oah.put(2, "two");
        REQUIRE_NOTHROW(oah.print());

        oah.remove(1);
        REQUIRE_NOTHROW(oah.print());
    }
}