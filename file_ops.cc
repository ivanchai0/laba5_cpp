#include "lab5.h"

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>

void Lab5::FillBinaryFile(string file_name, int count) {
  ofstream fout(file_name, ios::binary);
  for (int i = 0; i < count; i++) {
    int value = rand() % 101 - 50;
    fout.write((char*)&value, sizeof(value));
  }
  fout.close();
}

void Lab5::FillStructFile(string file_name, int count) {
  ofstream fout(file_name, ios::binary);
  string names[5] = {"Чемодан", "Сумка", "Коробка", "Рюкзак", "Пакет"};

  for (int p = 0; p < count; p++) {
    Passenger passenger;
    passenger.item_count = rand() % 4 + 1;

    for (int i = 0; i < passenger.item_count; i++) {
      string source = names[rand() % 5];

      for (int k = 0; k < 50; k++) {
        passenger.items[i].name[k] = '\0';
      }
      for (int k = 0; k < (int)source.size() && k < 49; k++) {
        passenger.items[i].name[k] = source[k];
      }

      passenger.items[i].weight = (rand() % 241) / 10.0f + 1.0f;
    }
    fout.write((char*)&passenger, sizeof(passenger));
  }
  fout.close();
}

void Lab5::FillTextFileOnePerLine(string file_name, int count) {
  ofstream fout(file_name);
  for (int i = 0; i < count; i++) {
    fout << (rand() % 201 - 100) << '\n';
  }
  fout.close();
}

void Lab5::FillTextFileSeveralPerLine(string file_name, int count) {
  ofstream fout(file_name);
  int written = 0;
  while (written < count) {
    int per_line = rand() % 5 + 1;
    if (per_line > count - written) {
      per_line = count - written;
    }

    for (int j = 0; j < per_line; j++) {
      if (j > 0) {
        fout << ' ';
      }
      fout << (rand() % 101 - 50);
    }
    fout << '\n';
    written += per_line;
  }
  fout.close();
}

void Lab5::FillTextFileWithLines(string file_name, string lines[], int count) {
  ofstream fout(file_name);
  for (int i = 0; i < count; i++) {
    fout << lines[i] << '\n';
  }
  fout.close();
}

void Lab5::ShowBinaryFile(string file_name) {
  ifstream fin(file_name, ios::binary);
  if (!fin.is_open()) {
    cout << "  Файл " << file_name << " не открыт.\n";
    return;
  }
  cout << "  Содержимое " << file_name << ": ";
  int value = 0;
  int shown = 0;
  while (fin.read((char*)&value, sizeof(value))) {
    cout << value << ' ';
    shown++;
  }
  if (shown == 0) {
    cout << "(пусто)";
  }
  cout << '\n';
  fin.close();
}

void Lab5::ShowStructFile(string file_name) {
  ifstream fin(file_name, ios::binary);
  if (!fin.is_open()) {
    cout << "  Файл " << file_name << " не открыт.\n";
    return;
  }
  Passenger passenger;
  int index = 0;
  while (fin.read((char*)&passenger, sizeof(passenger))) {
    index++;
    cout << "  Пассажир #" << index
         << " (предметов: " << passenger.item_count << "):\n";
    for (int i = 0; i < passenger.item_count; i++) {
      cout << "    - " << passenger.items[i].name
           << ", вес " << passenger.items[i].weight << " кг\n";
    }
  }
  if (index == 0) {
    cout << "  (файл пуст)\n";
  }
  fin.close();
}

void Lab5::ShowTextFile(string file_name) {
  ifstream fin(file_name);
  if (!fin.is_open()) {
    cout << "  Файл " << file_name << " не открыт.\n";
    return;
  }
  cout << "  Содержимое " << file_name << ":\n";
  string line = " ";
  int index = 0;
  while (getline(fin, line)) {
    cout << "    | " << line << '\n';
    index++;
  }
  if (index == 0) {
    cout << "    (пусто)\n";
  }
  fin.close();
}
