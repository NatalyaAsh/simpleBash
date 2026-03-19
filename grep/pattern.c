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

char *AllPatterns(ArgGrep *argGrep) {
  char *patterns = NULL;
  patterns = malloc(128 * sizeof(char));
  strcpy(patterns, "");
  for (int i = 0; i < argGrep->LenArrSamples; i++) {
    if (i > 0) {
      strcat(patterns, "|");
    }
    strcat(patterns, argGrep->Samples[i]);
  }
  return patterns;
}

void to_lower_case(char *str) {
  while (*str) {
    *str = tolower((unsigned char)*str);
    str++;
  }
}

int addSamlpe(ArgGrep *argGrep, char *sample) {
  int FlagErr = 0;
  size_t len = strlen(sample) + 1;
  argGrep->Samples[argGrep->LenArrSamples] = malloc(len);
  if (argGrep->Samples[argGrep->LenArrSamples] == NULL) {
    if (argGrep->FlagS == 0) printf("Ошибка выделения памяти\n");
    for (int j = 0; j < argGrep->LenArrSamples; j++) {
      free(argGrep->Samples[j]);
    }
    free(argGrep->Samples);
    FlagErr = 1;
  } else {
    strcpy(argGrep->Samples[argGrep->LenArrSamples], sample);
    argGrep->LenArrSamples++;
  }
  return FlagErr;
}

int AddSampleFromFile(ArgGrep *argGrep, char *file) {
  int flagErr = 0;
  FILE *fp;

  fp = fopen(file, "rb");
  if (fp == NULL) {
    if (argGrep->FlagS == 0) printf("Ошибка открытия файла\n");
    flagErr = 1;
  } else {
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
      size_t len = strlen(buffer) + 1;
      argGrep->Samples[argGrep->LenArrSamples] = malloc(len);
      if (argGrep->Samples[argGrep->LenArrSamples] == NULL) {
        if (argGrep->FlagS == 0) perror("Ошибка выделения памяти\n");
        for (int j = 0; j < argGrep->LenArrSamples; j++)
          free(argGrep->Samples[j]);
        free(argGrep->Samples);
        flagErr = 1;
      } else {
        strcpy(argGrep->Samples[argGrep->LenArrSamples], buffer);
        argGrep->LenArrSamples++;
      }
    }
    if (fclose(fp) != 0) {
      if (argGrep->FlagS == 0) printf("Ошибка закрытия файла\n");
      flagErr = 1;
    }
  }
  return flagErr;
}

int AddFile(ArgGrep *argGrep, char *file) {
  int FlagErr = 0;
  size_t len = strlen(file) + 1;
  argGrep->Files[argGrep->LenArrFiles] = malloc(len);
  if (argGrep->Files[argGrep->LenArrFiles] == NULL) {
    if (argGrep->FlagS == 0) printf("Ошибка выделения памяти\n");
    for (int j = 0; j < argGrep->LenArrFiles; j++) {
      free(argGrep->Files[j]);
    }
    free(argGrep->Files);
    FlagErr = 1;
  } else {
    strcpy(argGrep->Files[argGrep->LenArrFiles], file);
    argGrep->LenArrFiles++;
  }
  return FlagErr;
}

int structInit(ArgGrep *argGrep, int argc) {
  int flagErr = 0;
  argGrep->FlagI = 0;
  argGrep->FlagV = 0;
  argGrep->FlagC = 0;
  argGrep->FlagL = 0;
  argGrep->FlagN = 0;
  argGrep->FlagH = 0;
  argGrep->FlagS = 0;
  argGrep->FlagO = 0;
  argGrep->LenArrFiles = 0;
  argGrep->LenArrSamples = 0;
  argGrep->Files = (char **)malloc(argc * sizeof(char *));
  argGrep->Samples = (char **)malloc(argc * sizeof(char *));
  if ((argGrep->Files == NULL) || (argGrep->Samples == NULL)) {
    if (argGrep->FlagS == 0) printf("Ошибка выделения памяти\n");
    flagErr = 1;
  }
  return flagErr;
}