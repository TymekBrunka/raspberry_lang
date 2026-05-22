#ifndef DYNC_COMMON
#define DYNC_COMMON
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef DYNC_MALLOC
#define DYNC_MALLOC malloc
#endif

#ifndef DYNC_CALLOC
#define DYNC_CALLOC calloc
#endif

#ifndef DYNC_REALLOC
#define DYNC_REALLOC realloc
#endif

#ifndef DYNC_FREE
#define DYNC_FREE free
#endif

#ifndef DYNC_STRNCPY
#define DYNC_STRNCPY strncpy
#endif

#ifndef DYNC_MEMSET
#define DYNC_MEMSET memset
#endif

#ifndef DYNC_CLEAR_FREED
#define DYNC_CLEAR_FREED true
#endif

#endif // DYNC_COMMON
