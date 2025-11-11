#include <iostream>
#include "ChainingHash.h"
#include "OpenAddrHash.h"

int main() {
    ChainingHash<string, string>* ch = createChainingHash<string, string>(10);
    OpenAddrHash<string, string>* oah = createOAHash<string, string>(10);

    cout << "==== Метод цепочек ====" << endl;
    putHash<string, string>(ch, "1", "2");
    putHash<string, string>(ch, "3", "4");
    putHash<string, string>(ch, "1", "3");
    putHash<string, string>(ch, "22", "11");

    cout << "Достаем элементы по ключам 22 и 1:" << endl;
    cout << *getHash<string, string>(ch, "22") << endl;
    cout << *getHash<string, string>(ch, "1") << endl;

    printHash(ch);
    cout << "\nУдаление ключа 3" << endl << endl;

    removeHash<string, string>(ch, "3");
    printHash(ch);


    cout << "\n==== Метод открытой адресации ====" << endl;
    putHash<string, string>(oah, "hello", "goodbye");
    putHash<string, string>(oah, "smth", "testing");
    putHash<string, string>(oah, "active", "lazy");
    putHash<string, string>(oah, "Correlator", "Normalizer");

    cout << "Достаем элементы по ключам smth и active:" << endl;
    cout << getHash<string, string>(oah, "smth")->value << endl;
    cout << getHash<string, string>(oah, "active")->value << endl;

    printHash(oah);
    cout << "Удаление ключа Correlator и smth" << endl << endl;

    removeHash<string, string>(oah, "Correlator");
    removeHash<string, string>(oah, "smth");
    printHash(oah);

    return 0;
}