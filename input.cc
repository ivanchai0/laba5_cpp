#include "lab5.h"

#include <iostream>
#include <string>
#include <cstdlib>

int Lab5::ReadInt(string prompt, int lower, int upper) {
  int value = 0;
  while (true) {
    cout << prompt;
    cin >> value;

    if (cin.fail()) {
      if (cin.eof()) {
        cout << "\nКонец ввода. Выходим из программы.\n";
        exit(0);
      }
      cout << "  Ошибка: нужно ввести целое число.\n";
      cin.clear();
      cin.ignore(10000, '\n');
      continue;
    }

    int next = cin.peek();
    if (next != '\n' && next != ' ' && next != '\t' && next != EOF) {
      cout << "  Ошибка: введите только одно целое число.\n";
      cin.ignore(10000, '\n');
      continue;
    }
    cin.ignore(10000, '\n');

    if (value < lower || value > upper) {
      cout << "  Ошибка: число должно быть от " << lower
           << " до " << upper << ".\n";
      continue;
    }
    return value;
  }
}

int Lab5::ReadNonZero(string prompt) {
  int value = 0;
  while (true) {
    cout << prompt;
    cin >> value;

    if (cin.fail()) {
      if (cin.eof()) {
        cout << "\nКонец ввода. Выходим из программы.\n";
        exit(0);
      }
      cout << "  Ошибка: нужно ввести целое число.\n";
      cin.clear();
      cin.ignore(10000, '\n');
      continue;
    }

    int next = cin.peek();
    if (next != '\n' && next != ' ' && next != '\t' && next != EOF) {
      cout << "  Ошибка: введите только одно целое число.\n";
      cin.ignore(10000, '\n');
      continue;
    }
    cin.ignore(10000, '\n');

    if (value == 0) {
      cout << "  Ошибка: число не должно быть нулём.\n";
      continue;
    }
    return value;
  }
}

float Lab5::ReadFloat(string prompt, float lower) {
  float value = 0;
  while (true) {
    cout << prompt;
    cin >> value;

    if (cin.fail()) {
      if (cin.eof()) {
        cout << "\nКонец ввода. Выходим из программы.\n";
        exit(0);
      }
      cout << "  Ошибка: нужно ввести число.\n";
      cin.clear();
      cin.ignore(10000, '\n');
      continue;
    }

    int next = cin.peek();
    if (next != '\n' && next != ' ' && next != '\t' && next != EOF) {
      cout << "  Ошибка: введите только одно число.\n";
      cin.ignore(10000, '\n');
      continue;
    }
    cin.ignore(10000, '\n');

    if (value < lower) {
      cout << "  Ошибка: число должно быть не меньше " << lower << ".\n";
      continue;
    }
    return value;
  }
}

string Lab5::ReadLine(string prompt) {
  string line = " ";
  while (true) {
    cout << prompt;

    if (!getline(cin, line)) {
      if (cin.eof()) {
        cout << "\nКонец ввода. Выходим из программы.\n";
        exit(0);
      }
      cout << "  Ошибка чтения строки.\n";
      cin.clear();
      continue;
    }

    if (!line.empty()) {
      return line;
    }
    cout << "  Ошибка: строка не должна быть пустой.\n";
  }
}

void Lab5::Pause() {
  cout << "\nНажмите Enter, чтобы продолжить...";
  string line;
  getline(cin, line);
}
