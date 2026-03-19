#include "models.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

int ReadArgs(ArgCat *argCat, int argc, char *argv[]) {
  int flagErr = 0;
  for (int i = 1; i < argc; i++) {
    if (flagErr != 1) {
      if (strcmp(argv[i], "--number-nonblank") == 0)
        argCat->FlagB = 1;
      else if (strcmp(argv[i], "--number") == 0)
        argCat->FlagN = 1;
      else if (strcmp(argv[i], "--squeeze-blank") == 0)
        argCat->FlagS = 1;
      else if (strcmp(argv[i], "-b") == 0)
        argCat->FlagB = 1;
      else if (strcmp(argv[i], "-n") == 0)
        argCat->FlagN = 1;
      else if (strcmp(argv[i], "-s") == 0)
        argCat->FlagS = 1;
      else if (strcmp(argv[i], "-e") == 0) {
        argCat->FlagE = 1;
        argCat->FlagV = 1;
      } else if (strcmp(argv[i], "-t") == 0) {
        argCat->FlagT = 1;
        argCat->FlagV = 1;
      } else if (strcmp(argv[i], "-E") == 0)
        argCat->FlagE = 1;
      else if (strcmp(argv[i], "-T") == 0)
        argCat->FlagT = 1;
      else
        flagErr = AddFile(argCat, argv[i]);
    }
  }
  return flagErr;
}

int structInit(ArgCat *argCat, int argc) {
  int flagErr = 0;
  argCat->FlagB = 0;
  argCat->FlagE = 0;
  argCat->FlagN = 0;
  argCat->FlagS = 0;
  argCat->FlagT = 0;
  argCat->FlagV = 0;
  argCat->LenArrFiles = 0;
  argCat->Files = (char **)malloc(argc * sizeof(char *));
  if (argCat->Files == NULL) {
    printf("Ошибка выделения памяти\n");
    flagErr = 1;
  }
  return flagErr;
}

int AddFile(ArgCat *argCat, char *file) {
  int FlagErr = 0;
  size_t len = strlen(file) + 1;
  argCat->Files[argCat->LenArrFiles] = malloc(len);
  if (argCat->Files[argCat->LenArrFiles] == NULL) {
    perror("Ошибка выделения памяти");
    for (int j = 0; j < argCat->LenArrFiles; j++) free(argCat->Files[j]);
    free(argCat->Files);
    argCat->LenArrFiles = 0;
    FlagErr = 1;
  } else {
    strcpy(argCat->Files[argCat->LenArrFiles], file);
    argCat->LenArrFiles++;
  }
  return FlagErr;
}

int ProcessingFileWithT(ArgCat *argCat) {
  int flagErr = 0;
  for (int i = 0; i < argCat->LenArrFiles; i++) {
    FILE *fp;
    fp = fopen(argCat->Files[i], "r");  //"rb"
    if (fp == NULL) {
      perror("Ошибка открытия файла");
      flagErr = 1;
    } else {
      int c;
      while ((c = fgetc(fp)) != EOF) {
        if (c == '\t')
          printf("^I");
        else if (argCat->FlagV)
          if (c < 32 && c != '\t' && c != '\n')
            printf("^%c", c + 64);
          else if (c > 127 && c < 160)
            printf("M-^%c", c - 64);
          else if (c == 127)
            printf("^?");
          else if (c == 173)
            printf("M-%c", c - 128);
          else
            printf("%c", c);
        else
          printf("%c", c);
      }
      if (fclose(fp) != 0) {
        perror("Ошибка закрытия файла");
        flagErr = 1;
      }
    }
  }
  return flagErr;
}

int ProcessingFileWithoutFlags(ArgCat *argCat) {
  int flagErr = 0;
  for (int i = 0; i < argCat->LenArrFiles; i++) {
    FILE *fp;
    fp = fopen(argCat->Files[i], "r");  //"rb"
    if (fp == NULL) {
      perror("Ошибка открытия файла");
      flagErr = 1;
    } else {
      int c;
      while ((c = fgetc(fp)) != EOF) putchar(c);
      if (fclose(fp) != 0) {
        perror("Ошибка закрытия файла");
        flagErr = 1;
      }
    }
  }
  return flagErr;
}