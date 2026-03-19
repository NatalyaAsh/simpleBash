#ifndef MODELS_H
#define MODELS_H

// -b  Пронумеровать непустые строки
// -e  Отображать символы конца строки как $
// -n  Пронумеровать все строки
// -s  Сжимать несколько смежных пустых строк в одну
// -t  Отображать табы как ^I

typedef struct {
  int FlagB;
  int FlagE;
  int FlagN;
  int FlagS;
  int FlagT;
  int FlagV;
  char** Files;
  int LenArrFiles;
}ArgCat;

int ReadArgs(ArgCat* argCat, int arg, char* argv[]);
//int ProcessingFile(ArgCat* argCat);

int ProcessingFileWithB(ArgCat *argCat);
int ProcessingFileWithN(ArgCat *argCat);
int ProcessingFileWithS(ArgCat *argCat);
int ProcessingFileWithE(ArgCat *argCat);
int ProcessingFileWithT(ArgCat *argCat);
int ProcessingFileWithoutFlags(ArgCat *argCat);

int structInit(ArgCat *argCat, int argc);
int AddFile(ArgCat *argCat, char* file);
#endif
