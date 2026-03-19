#ifndef MODELS_H
#define MODELS_H

// -e - Шаблон
// -i - Игнорирует различия регистра
// -v - Инвертирует смысл поиска соответствий
// -c - Выводит только количество совпадающих строк
// -l - Выводит только совпадающие файлы
// -n - Предваряет каждую строку вывода номером строки из файла ввода

// -h - Выводит совпадающие строки, не предваряя их именами файлов
// -s - Подавляет сообщения об ошибках о несуществующих или нечитаемых файлах
// -f file - Получает регулярные выражения из файла
// -o - Печатает только совпадающие (непустые) части совпавшей строки

#define BUFFER_SIZE 5010

typedef struct {
  int FlagI;
  int FlagV;
  int FlagC;
  int FlagL;
  int FlagN;
  int FlagH;
  int FlagS;
  int FlagO;
  char** Samples;
  int LenArrSamples;
  char** Files;
  int LenArrFiles;
} ArgGrep;

// models.c
int ReadArgsGrep(ArgGrep* argGrep, int arg, char* argv[]);

// pattern.c
char* AllPatterns(ArgGrep* argGrep);
void to_lower_case(char* str);
int addSamlpe(ArgGrep* argGrep, char* sample);
int AddSampleFromFile(ArgGrep* argGrep, char* file);
int AddFile(ArgGrep* argGrep, char* file);
int structInit(ArgGrep* argGrep, int argc);

// procfile1.c
int ProcessingFileWithI(ArgGrep* argGrep);
int ProcessingFileWithV(ArgGrep* argGrep);

// procfile2.c
int ProcessingFileWithC(ArgGrep* argGrep);
int ProcessingFileWithL(ArgGrep* argGrep);

// procfile3.c
int ProcessingFileWithN(ArgGrep* argGrep);
int ProcessingFileWithoutFlag(ArgGrep* argGrep);

#endif
