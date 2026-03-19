#include <stdio.h>
#include <stdlib.h>

#include "models.h"

#define BUFFER_SIZE 1024

// -b  Пронумеровать непустые строки
// -e  Отображать символы конца строки как $
// -n  Пронумеровать все строки
// -s  Сжимать несколько смежных пустых строк в одну
// -t  Отображать табы как ^I

int main(int argc, char *argv[]) {
  ArgCat argCat;
  if (structInit(&argCat, argc) == 0) {
    if (ReadArgs(&argCat, argc, argv) == 0) {
      int res1;
      if (argCat.FlagB == 1)
        res1 = ProcessingFileWithB(&argCat);
      else if (argCat.FlagN == 1)
        res1 = ProcessingFileWithN(&argCat);
      else if (argCat.FlagS == 1)
        res1 = ProcessingFileWithS(&argCat);
      else if (argCat.FlagT == 1)
        res1 = ProcessingFileWithT(&argCat);
      else if (argCat.FlagE == 1)
        res1 = ProcessingFileWithE(&argCat);
      else
        res1 = ProcessingFileWithoutFlags(&argCat);
      if (res1 == 1) perror("Произошла ошибка");
    } else
      perror("Ошибка в аргументах\n");
  }
  for (int i = 0; i < argCat.LenArrFiles; i++) free(argCat.Files[i]);
  free(argCat.Files);
  return 0;
}
