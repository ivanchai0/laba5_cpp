#include "lab5.h"

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <iomanip>

void Lab5::RunTask1() {
  cout << "\n=== Задание 1 ===\n"
       << "Оставить в новом файле числа, которые делятся на m "
          "и не делятся на n.\n";

  int count = ReadInt("Сколько чисел записать в исходный файл? (1..1000): ", 1, 1000);
  FillBinaryFile("task1_in.bin", count);
  cout << "Исходный файл создан.\n";
  ShowBinaryFile("task1_in.bin");

  int m = ReadNonZero("Введите m (не 0): ");
  int n = ReadNonZero("Введите n (не 0): ");

  ifstream fin("task1_in.bin", ios::binary);
  ofstream fout("task1_out.bin", ios::binary);

  int value = 0;
  int written = 0;
  while (fin.read((char*)&value, sizeof(value))) {
    if (value % m == 0 && value % n != 0) {
      fout.write((char*)&value, sizeof(value));
      written++;
    }
  }
  fin.close();
  fout.close();

  cout << "В новый файл записано чисел: " << written << '\n';
  ShowBinaryFile("task1_out.bin");

  Pause();
}

void Lab5::RunTask2() {
  cout << "\n=== Задание 2 ===\n"
       << "Скопировать числа в матрицу n x n "
          "и заменить каждую строку на её минимум.\n";

  int n = ReadInt("Введите n (1..10): ", 1, 10);
  int count = ReadInt("Сколько чисел записать в исходный файл? (1..1000): ", 1, 1000);

  FillBinaryFile("task2_in.bin", count);
  cout << "Исходный файл создан.\n";
  ShowBinaryFile("task2_in.bin");

  int matrix[10][10];

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      matrix[i][j] = 0;
    }
  }

  ifstream fin("task2_in.bin", ios::binary);
  int value = 0;
  int index = 0;
  while (index < n * n && fin.read((char*)&value, sizeof(value))) {
    matrix[index / n][index % n] = value;
    index++;
  }
  fin.close();

  if (index < n * n) {
    cout << "В файле было " << index
         << " чисел, остальные ячейки — нули.\n";
  }

  cout << "Исходная матрица:\n";
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cout << setw(6) << matrix[i][j];
    }
    cout << '\n';
  }

  for (int i = 0; i < n; i++) {
    int min_value = matrix[i][0];
    for (int j = 1; j < n; j++) {
      if (matrix[i][j] < min_value) min_value = matrix[i][j];
    }
    for (int j = 0; j < n; j++) {
      matrix[i][j] = min_value;
    }
  }

  cout << "Результат:\n";
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      cout << setw(6) << matrix[i][j];
    }
    cout << '\n';
  }

  Pause();
}

void Lab5::RunTask3() {
  cout << "\n=== Задание 3 ===\n"
       << "Проверить, есть ли пассажир с ОДНИМ предметом багажа "
          "массой меньше m.\n";

  int count = ReadInt("Сколько пассажиров записать в файл? (1..50): ", 1, 50);
  FillStructFile("task3.bin", count);
  cout << "Файл создан.\n";
  ShowStructFile("task3.bin");

  float m = ReadFloat("Введите m (кг, больше 0): ", 0.01f);

  ifstream fin("task3.bin", ios::binary);
  Passenger passenger;
  bool found = false;
  while (fin.read((char*)&passenger, sizeof(passenger))) {
    if (passenger.item_count == 1 && passenger.items[0].weight < m) {
      found = true;
      break;
    }
  }
  fin.close();

  if (found) {
    cout << "Ответ: ДА, такой пассажир есть.\n";
  } else {
    cout << "Ответ: НЕТ, такого пассажира нет.\n";
  }

  Pause();
}

void Lab5::RunTask4() {
  cout << "\n=== Задание 4 ===\n"
       << "Найти разность максимального и минимального элементов.\n";

  int count = ReadInt("Сколько чисел записать? (1..1000): ", 1, 1000);
  FillTextFileOnePerLine("task4.txt", count);
  cout << "Файл создан.\n";
  ShowTextFile("task4.txt");

  ifstream fin("task4.txt");
  int value = 0;
  bool first = true;
  int min_value = 0;
  int max_value = 0;
  while (fin >> value) {
    if (first) {
      min_value = value;
      max_value = value;
      first = false;
    } else {
      if (value < min_value) {
        min_value = value;
      }
      if (value > max_value) {
        max_value = value;
      }
    }
  }
  fin.close();

  cout << "Минимум: " << min_value
       << ", максимум: " << max_value << '\n';
  cout << "Разность: " << (max_value - min_value) << '\n';

  Pause();
}

void Lab5::RunTask5() {
  cout << "\n=== Задание 5 ===\n"
       << "Найти минимальный элемент.\n";

  int count = ReadInt("Сколько чисел записать? (1..1000): ", 1, 1000);
  FillTextFileSeveralPerLine("task5.txt", count);
  cout << "Файл создан.\n";
  ShowTextFile("task5.txt");

  ifstream fin("task5.txt");
  int value = 0;
  bool first = true;
  int min_value = 0;
  while (fin >> value) {
    if (first) {
      min_value = value;
      first = false;
    } else if (value < min_value) {
      min_value = value;
    }
  }
  fin.close();

  cout << "Минимальный элемент: " << min_value << '\n';

  Pause();
}

void Lab5::RunTask6() {
  cout << "\n=== Задание 6 ===\n"
       << "Переписать строки, начинающиеся с заданного символа.\n";

  int line_count = ReadInt("Сколько строк ввести? (1..10): ", 1, 10);

  string lines[10];
  for (int i = 0; i < line_count; i++) {
    cout << "Строка " << (i + 1) << ": ";
    if (!getline(cin, lines[i])) {
      cout << "\nКонец ввода. Выходим из программы.\n";
      exit(0);
    }
  }

  FillTextFileWithLines("task6_in.txt", lines, line_count);
  cout << "Исходный файл создан.\n";
  ShowTextFile("task6_in.txt");

  string prefix = ReadLine("Введите символ или слово, с которого "
                           "должна начинаться строка: ");

  ifstream fin("task6_in.txt");
  ofstream fout("task6_out.txt");
  string line = " ";
  int written = 0;

  while (getline(fin, line)) {
    bool matches = true;

    if (line.size() < prefix.size()) {
      matches = false;
    } else {
      for (int i = 0; i < (int)prefix.size(); i++) {
        if (line[i] != prefix[i]) {
          matches = false;
          break;
        }
      }
    }

    if (matches) {
      fout << line << '\n';
      written++;
    }
  }
  fin.close();
  fout.close();

  cout << "Переписано строк: " << written << '\n';
  ShowTextFile("task6_out.txt");

  Pause();
}
