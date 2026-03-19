#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "models.h"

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

int main(int argc, char *argv[]) {
  ArgGrep argGrep;
  int flagErr = 0;
  if (argv == NULL || argc < 3) {
    printf("Нет аргументов\n");
    return 0;
  }

  if (structInit(&argGrep, argc) == 0) {
    flagErr = ReadArgsGrep(&argGrep, argc, argv);
  } else {
    flagErr = 1;
    if (argGrep.FlagS == 0) printf("Произошла ошибка при считывании данных\n");
  }
  if (flagErr == 0) {
    if (argGrep.FlagI == 1)
      flagErr = ProcessingFileWithI(&argGrep);
    else if (argGrep.FlagV == 1)
      flagErr = ProcessingFileWithV(&argGrep);
    else if (argGrep.FlagC == 1)
      flagErr = ProcessingFileWithC(&argGrep);
    else if (argGrep.FlagL == 1)
      flagErr = ProcessingFileWithL(&argGrep);
    else if (argGrep.FlagN == 1)
      flagErr = ProcessingFileWithN(&argGrep);
    else
      flagErr = ProcessingFileWithoutFlag(&argGrep);
  }
  if (flagErr == 1 && argGrep.FlagS == 0) {
    // printf("Произошла ошибка при выводе\n");
  }

  for (int i = 0; i < argGrep.LenArrFiles; i++) free(argGrep.Files[i]);
  free(argGrep.Files);
  for (int i = 0; i < argGrep.LenArrSamples; i++) free(argGrep.Samples[i]);
  free(argGrep.Samples);
  return 0;
}
