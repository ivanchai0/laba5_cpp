#include "lab5.h"

#include <iostream>

void Lab5::RunMenu() {
  while (true) {
    cout << "\n====================================\n"
         << "1 - Задание 1 (бинарные файлы)\n"
         << "2 - Задание 2 (матрица)\n"
         << "3 - Задание 3 (структуры)\n"
         << "4 - Задание 4 (числа построчно)\n"
         << "5 - Задание 5 (числа в строке)\n"
         << "6 - Задание 6 (строки)\n"
         << "0 - Выход\n"
         << "====================================\n";

    int choice = ReadInt("Ваш выбор: ", 0, 6);

    if (choice == 0) {
      cout << "До свидания!\n";
      return;
    } else if (choice == 1) {
      RunTask1();
    } else if (choice == 2) {
      RunTask2();
    } else if (choice == 3) {
      RunTask3();
    } else if (choice == 4) {
      RunTask4();
    } else if (choice == 5) {
      RunTask5();
    } else if (choice == 6) {
      RunTask6();
    }
  }
}
