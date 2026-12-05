typedef struct {
  char **lines;
  int count;
} TextFile;

TextFile *textfile_load(char const *path);
void textfile_free(TextFile *tf);
