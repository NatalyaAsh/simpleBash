#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "models.h"

#define BUFFER_SIZE 1024

int ProcessingFileWithB(ArgCat *argCat) {
  int flagErr = 0;
  int prev_c = '\n';
  // int iB = 1;  // for Ubuntu
  for (int i = 0; i < argCat->LenArrFiles; i++) {
    FILE *fp;
    fp = fopen(argCat->Files[i], "r");

    if (fp == NULL) {
      perror("Ошибка открытия файла");
      flagErr = 1;
    } else {
      int iB = 1;  // for Macbook
      int flagBeginRow = 1;
      int c;
      while ((c = fgetc(fp)) != EOF) {
        if (flagBeginRow == 1 && c != '\n') {
          printf("%6d", iB);
          putchar(9);
          iB++;
          flagBeginRow = 0;
        }
        putchar(c);
        if (c == '\n' && prev_c != '\n') flagBeginRow = 1;
        prev_c = c;
      }
      if (fclose(fp) != 0) {
        perror("Ошибка закрытия файла");
        flagErr = 1;
      }
    }
  }
  return flagErr;
}

int ProcessingFileWithN(ArgCat *argCat) {
  int flagErr = 0;
  // int iN = 1;  // for Ubuntu
  for (int i = 0; i < argCat->LenArrFiles; i++) {
    FILE *fp;
    fp = fopen(argCat->Files[i], "r");
    if (fp == NULL) {
      perror("Ошибка открытия файла");
      flagErr = 1;
    } else {
      int iN = 1;  // for Macbook
      int flagBeginRow = 1;
      int c;
      while ((c = fgetc(fp)) != EOF) {
        if (flagBeginRow == 1) {
          printf("%6d", iN);
          putchar(9);
          iN++;
          flagBeginRow = 0;
        }
        putchar(c);
        if (c == '\n') flagBeginRow = 1;
      }
      if (fclose(fp) != 0) {
        perror("Ошибка закрытия файла");
        flagErr = 1;
      }
    }
  }
  return flagErr;
}

int ProcessingFileWithS(ArgCat *argCat) {
  int flagErr = 0;
  for (int i = 0; i < argCat->LenArrFiles; i++) {
    FILE *fp;
    fp = fopen(argCat->Files[i], "r");  //"rb"
    if (fp == NULL) {
      perror("Ошибка открытия файла");
      flagErr = 1;
    } else {
      int c;
      int prev_c = '\n';
      int empty = 0;
      while ((c = fgetc(fp)) != EOF) {
        if ((c == '\n') && (prev_c == '\n')) {
          empty++;
        } else {
          empty = 0;
        }
        if (empty <= 1) putchar(c);
        prev_c = c;
      }
      if (fclose(fp) != 0) {
        perror("Ошибка закрытия файла");
        flagErr = 1;
      }
    }
  }
  return flagErr;
}

int ProcessingFileWithE(ArgCat *argCat) {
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
        if (c == '\n') printf("$");
        if (argCat->FlagV)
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