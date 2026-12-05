#ifndef GLASS__FILE_H
#define GLASS__FILE_H

#include "types.h"

typedef struct FileContent {
  u8* data;
  usize size;
} FileContent;

FileContent read_binary_file(cstr path);

#endif
