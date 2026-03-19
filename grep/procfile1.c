#include <ctype.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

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

int ProcessingFileWithI(ArgGrep *argGrep) {
  int FlagErr = 0;
  char *patterns;
  char fileName[128];
  patterns = AllPatterns(argGrep);
  to_lower_case(patterns);
  regex_t preg;
  int reti;
  reti = regcomp(&preg, patterns, REG_EXTENDED);
  if (reti) {
    if (argGrep->FlagS == 0)
      printf("Не удалось скомпилировать регулярное выражение\n");
    FlagErr = 1;
  }

  for (int i = 0; i < argGrep->LenArrFiles; i++) {
    if ((argGrep->LenArrFiles > 1) && (argGrep->FlagH == 0)) {
      strcpy(fileName, argGrep->Files[i]);
      strcat(fileName, ":");
    } else {
      strcpy(fileName, "");
    }
    FILE *fp;
    fp = fopen(argGrep->Files[i], "rb");
    if (fp == NULL) {
      if (argGrep->FlagS == 0)
        printf("grep: %s: No such file or directory\n", argGrep->Files[i]);
      FlagErr = 1;
    }
    if (FlagErr == 0) {
      int lastChar = 0;
      char buffer[BUFFER_SIZE];
      while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        char ignorCase[BUFFER_SIZE];
        strcpy(ignorCase, buffer);
        to_lower_case(ignorCase);
        reti = regexec(&preg, ignorCase, 0, NULL, 0);
        if (reti == 0) {
          printf("%s%s", fileName, buffer);
          if (buffer[strlen(buffer) - 1] == '\n')
            lastChar = 0;
          else
            lastChar = 1;
        } else if (reti != REG_NOMATCH) {
          if (argGrep->FlagS == 0)
            printf("Ошибка при выполнении рег.выражения\n");
        }
      }
      if (lastChar == 1) printf("\n");
    }
    if ((fp != NULL) && (fclose(fp) != 0)) {
      if (argGrep->FlagS == 0) printf("Ошибка закрытия файла\n");
      FlagErr = 1;
    }
  }
  regfree(&preg);
  if (patterns != NULL) {
    free(patterns);
  }
  return FlagErr;
}

int ProcessingFileWithV(ArgGrep *argGrep) {
  int FlagErr = 0;
  char *patterns;
  char fileName[128];
  patterns = AllPatterns(argGrep);
  regex_t preg;
  int reti;
  reti = regcomp(&preg, patterns, REG_EXTENDED);
  if (reti) {
    if (argGrep->FlagS == 0)
      printf("Не удалось скомпилировать регулярное выражение\n");
    FlagErr = 1;
  }

  for (int i = 0; i < argGrep->LenArrFiles; i++) {
    if ((argGrep->LenArrFiles > 1) && (argGrep->FlagH == 0)) {
      strcpy(fileName, argGrep->Files[i]);
      strcat(fileName, ":");
    } else {
      strcpy(fileName, "");
    }
    FILE *fp;
    fp = fopen(argGrep->Files[i], "rb");
    if (fp == NULL) {
      if (argGrep->FlagS == 0)
        printf("grep: %s: No such file or directory\n", argGrep->Files[i]);
      FlagErr = 1;
    }
    if (FlagErr == 0) {
      int lastChar = 0;
      char buffer[BUFFER_SIZE];
      while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        reti = regexec(&preg, buffer, 0, NULL, 0);

        int result = 1;
        if (reti == 0) {
          result = 1;
        } else if (reti == REG_NOMATCH) {
          result = 0;
        } else {
          if (argGrep->FlagS == 0)
            printf("Ошибка при выполнении рег.выражения\n");
        }
        result = !result;
        if (result == 1) {
          printf("%s%s", fileName, buffer);
          if (buffer[strlen(buffer) - 1] == '\n')
            lastChar = 0;
          else
            lastChar = 1;
        }
      }
      if (lastChar == 1) printf("\n");
    }
    if ((fp != NULL) && (fclose(fp) != 0)) {
      if (argGrep->FlagS == 0) printf("Ошибка закрытия файла\n");
      FlagErr = 1;
    }
  }
  regfree(&preg);
  if (patterns != NULL) {
    free(patterns);
  }
  return FlagErr;
}