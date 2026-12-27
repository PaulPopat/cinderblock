#include "FileLoader.h"
#include <stdio.h>
#include <stdlib.h>

char* Loader::load_file(const char* path)
{
  auto fp = fopen(path, "rb");
  if (NULL == fp) {
    return nullptr;
  }

  auto rc = fseek(fp, 0L, SEEK_END);
  if (0 != rc) {
    return nullptr;
  }

  long off_end;
  if (0 > (off_end = ftell(fp))) {
    return nullptr;
  }
  auto fsz = (size_t)off_end;

  auto buf = (char*)malloc(fsz);
  if (NULL == buf) {
    return nullptr;
  }

  rewind(fp);

  if (fsz != fread(buf, 1, fsz, fp)) {
    free(buf);
    return nullptr;
  }

  if (EOF == fclose(fp)) {
    free(buf);
    return nullptr;
  }

  return buf;
}
