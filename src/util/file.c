#include "file.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <vulkan/vk_platform.h>

#include "log.h"

const FileContent NULL_FILE = {
  .data = NULL,
  .size = 0,
};

FileContent read_binary_file(cstr path) {

  FILE *file = fopen(path, "rb");

  if (!file) return NULL_FILE;

  if (fseek(file, 0, SEEK_END)) {
    fclose(file);
    return NULL_FILE;
  }

  i64 pos = ftell(file);
  if (pos < 0) {
    fclose(file);
    return NULL_FILE;
  }
  usize size = pos;

  u8* buffer;
  MALLOC_CHECK(buffer = malloc(size ? size * sizeof(u8) : 1));
  
  rewind(file);
  if (fread(buffer, sizeof(u8), size, file) != size) {
    free(buffer);
    fclose(file);
    return NULL_FILE;
  }

  fclose(file);

  return (FileContent) {
    .data = buffer,
    .size = size
  };
}
