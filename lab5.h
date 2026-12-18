#ifndef LAB5_H_
#define LAB5_H_

#include <string>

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

  static int ReadInt(string prompt, int lower, int upper);
  static int ReadNonZero(string prompt);
  static float ReadFloat(string prompt, float lower);
  static string ReadLine(string prompt);
  static void Pause();

  static void FillBinaryFile(string file_name, int count);
  static void FillStructFile(string file_name, int count);
  static void FillTextFileOnePerLine(string file_name, int count);
  static void FillTextFileSeveralPerLine(string file_name, int count);
  static void FillTextFileWithLines(string file_name, string lines[], int count);

  static void ShowBinaryFile(string file_name);
  static void ShowStructFile(string file_name);
  static void ShowTextFile(string file_name);

  static void RunTask1();
  static void RunTask2();
  static void RunTask3();
  static void RunTask4();
  static void RunTask5();
  static void RunTask6();
  static void RunMenu();
};

#endif  // LAB5_H_
