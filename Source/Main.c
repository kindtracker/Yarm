#include <stdio.h>

int main(int Argc, char *Argv[]) {
  char *FilePath = NULL;

  for (int Idx = 1; Idx < Argc; Idx++) {
    char *Argument = Argv[Idx];

    if (strcmp(Argument, "-File") == 0 || strcmp(Argument, "-FilePath") == 0) {
      if (Idx + 1 >= Argc) {
        LogFatal("Missing file path argument");
        return 1;
      }

      Idx++;
      FilePath = Argv[Idx];
    }
  }

  if (FilePath == NULL) {
    LogFatal("No input file");
    return 1;
  }

  const char *InputFile = Fopen(FilePath, "rb", &Size);

  if (!InputFile) {
    LogFatal("Failed to open input file");
    return 1;
  }

  FileObjectType *FileObject = Parse3dsxFile(InputFile, Size);

  if (!FileObject) {
    free(InputFile);
    return 1;
  }

  int Result = ArmRecompile(Process);

  return 0;
}
