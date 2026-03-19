#include "models.h"

// #include <ctype.h>
// #include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// #include <unistd.h>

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

int ReadArgsGrep(ArgGrep *argGrep, int argc, char *argv[]) {
  int arrayArgv[argc];
  for (int i = 0; i < argc; i++) {
    arrayArgv[i] = -1;
  }
  int flagErr = 0;
  for (int i = 1; i < argc; i++) {
    if (flagErr != 1) {
      if (strcmp(argv[i], "-i") == 0)
        argGrep->FlagI = 1;
      else if (strcmp(argv[i], "-v") == 0)
        argGrep->FlagV = 1;
      else if (strcmp(argv[i], "-c") == 0)
        argGrep->FlagC = 1;
      else if (strcmp(argv[i], "-l") == 0)
        argGrep->FlagL = 1;
      else if (strcmp(argv[i], "-n") == 0)
        argGrep->FlagN = 1;
      else if (strcmp(argv[i], "-s") == 0)
        argGrep->FlagS = 1;
      else if (strcmp(argv[i], "-h") == 0)
        argGrep->FlagH = 1;
      else if (strcmp(argv[i], "-o") == 0)
        argGrep->FlagO = 1;
      else if (strcmp(argv[i], "-iv") == 0) {
        argGrep->FlagI = 1;
        argGrep->FlagV = 1;
      } else if (strcmp(argv[i], "-ic") == 0) {
        argGrep->FlagI = 1;
        argGrep->FlagC = 1;
      } else if (strcmp(argv[i], "-il") == 0) {
        argGrep->FlagI = 1;
        argGrep->FlagL = 1;
      } else if (strcmp(argv[i], "-in") == 0) {
        argGrep->FlagI = 1;
        argGrep->FlagN = 1;
      } else if (strcmp(argv[i], "-e") == 0)
        if ((i < argc - 1) && (addSamlpe(argGrep, argv[i + 1]) == 0))
          i++;
        else
          flagErr = 1;
      else if (strcmp(argv[i], "-f") == 0)
        if ((i < argc - 1) && (AddSampleFromFile(argGrep, argv[i + 1]) == 0))
          i++;
        else
          flagErr = 1;
      else {
        arrayArgv[i] = i;
      }
    }
  }
  for (int i = 0; i < argc; i++) {
    if (arrayArgv[i] != -1) {
      if (argGrep->LenArrSamples == 0)
        flagErr = addSamlpe(argGrep, argv[i]);
      else
        flagErr = AddFile(argGrep, argv[i]);
    }
  }
  return flagErr;
}
