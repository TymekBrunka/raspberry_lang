#ifndef DYNC_ARENA
#define DYNC_ARENA
#include <dynamic_c/dync_array.h>
#include <stdint.h>

#ifndef DYNC_ARENA_PAGE_SIZE
#define DYNC_ARENA_PAGE_SIZE 4096
#endif

typedef struct dync_page {
  uint8_t data[];
} dync_page;

#endif // DYNC_ARENA
