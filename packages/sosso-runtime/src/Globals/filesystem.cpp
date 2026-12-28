#include "filesystem.h"

Mem Globals::filesystem_read(const Mem& props)
{
  auto path = props.get_struct()["_s"].get_string();
  auto fp = fopen(path.c_str(), "rb");
  if (NULL == fp) {
    return Mem::Null();
  }

  auto rc = fseek(fp, 0L, SEEK_END);
  if (0 != rc) {
    return Mem::Null();
  }

  long off_end;
  if (0 > (off_end = ftell(fp))) {
    return Mem::Null();
  }
  auto fsz = (size_t)off_end;

  auto buf = (char*)malloc(fsz);
  if (NULL == buf) {
    return Mem::Null();
  }

  rewind(fp);

  if (fsz != fread(buf, 1, fsz, fp)) {
    free(buf);
    return Mem::Null();
  }

  if (EOF == fclose(fp)) {
    free(buf);
    return Mem::Null();
  }

  auto result = Mem::FromString(buf);
  delete buf;
  return result;
}
