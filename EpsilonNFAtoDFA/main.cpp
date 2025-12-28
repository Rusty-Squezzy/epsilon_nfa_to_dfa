#include <iostream>
#include "tests.h"
#include <cstdlib>

using namespace std;

int main() {
    setlocale(LC_ALL, "");

    while (true) {
        cout << "меню:" << endl;
        cout << "1. тест 1 (ветвление a|b)\n";
        cout << "2. тест 2 ((a|b)*abb)\n";
        cout << "3. тест 3 (цепочка eps)\n";
        cout << "4. ввести автомат вручную\n";
        cout << "0. выход :((( не уходите пожалуйста не оставл€йте мен€ здесь одного....." << endl;
        cout << "выбор: ";

        int choice;
        cin >> choice;
        if (choice == 0) break;

        system("cls");

        switch (choice) {
        case 1: runTest1(); break;
        case 2: runTest2(); break;
        case 3: runTest3(); break;
        case 4: manualInput(); break;
        default: cout << "неверный ввод!" << endl;
        }
    }
    return 0;
}