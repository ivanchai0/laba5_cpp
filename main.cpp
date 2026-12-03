#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

class Lab5 {
public:
  struct LuggageItem {
    char name[50];
    float weight;
  };

  struct Passenger {
    int item_count;
    LuggageItem items[10];
  };

  static int ReadInt(string prompt, int lower, int upper) {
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

  static int ReadNonZero(string prompt) {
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

  static float ReadFloat(string prompt, float lower) {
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

  static string ReadLine(string prompt) {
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

      if (!line.empty()) return line;
      cout << "  Ошибка: строка не должна быть пустой.\n";
    }
  }

  static void Pause() {
    cout << "\nНажмите Enter, чтобы продолжить...";
    string line;
    getline(cin, line);
  }

  static void FillBinaryFile(string file_name, int count) {
    ofstream fout(file_name, ios::binary);
    for (int i = 0; i < count; i++) {
      int value = rand() % 101 - 50;
      fout.write((char*)&value, sizeof(value));
    }
    fout.close();
  }

  static void FillStructFile(string file_name, int count) {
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

  static void FillTextFileOnePerLine(string file_name, int count) {
    ofstream fout(file_name);
    for (int i = 0; i < count; i++) {
      fout << (rand() % 201 - 100) << '\n';
    }
    fout.close();
  }

  static void FillTextFileSeveralPerLine(string file_name, int count) {
    ofstream fout(file_name);
    int written = 0;
    while (written < count) {
      int per_line = rand() % 5 + 1;
      if (per_line > count - written) per_line = count - written;

      for (int j = 0; j < per_line; j++) {
        if (j > 0) fout << ' ';
        fout << (rand() % 101 - 50);
      }
      fout << '\n';
      written += per_line;
    }
    fout.close();
  }

  static void FillTextFileWithLines(string file_name, string lines[], int count) {
    ofstream fout(file_name);
    for (int i = 0; i < count; i++) {
      fout << lines[i] << '\n';
    }
    fout.close();
  }

  static void ShowBinaryFile(string file_name) {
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
    if (shown == 0) cout << "(пусто)";
    cout << '\n';
    fin.close();
  }

  static void ShowStructFile(string file_name) {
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
    if (index == 0) cout << "  (файл пуст)\n";
    fin.close();
  }

  static void ShowTextFile(string file_name) {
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
    if (index == 0) cout << "    (пусто)\n";
    fin.close();
  }

  static void RunTask1() {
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

  static void RunTask2() {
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

  static void RunTask3() {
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

  static void RunTask4() {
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
        if (value < min_value) min_value = value;
        if (value > max_value) max_value = value;
      }
    }
    fin.close();

    cout << "Минимум: " << min_value
         << ", максимум: " << max_value << '\n';
    cout << "Разность: " << (max_value - min_value) << '\n';

    Pause();
  }

  static void RunTask5() {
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

  static void RunTask6() {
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

  static void RunMenu() {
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
};

int main() {
  srand(time(0));
  Lab5::RunMenu();
  return 0;
}
