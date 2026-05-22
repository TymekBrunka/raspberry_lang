#ifndef DYNC_ARRAY
#define DYNC_ARRAY
#include <dynamic_c/dync_common.h>

#define dync_array_implement(el_t, typeof_size)                                \
  dync_array_implement_headers(el_t, typeof_size);                             \
  dync_array_implement_body(el_t, typeof_size);

#define dync_array_implement_headers(el_t, typeof_size)                        \
  typedef struct el_t##_array {                                                \
    el_t *items;                                                               \
    typeof_size length;                                                        \
    typeof_size capacity;                                                      \
  } el_t##_array;                                                              \
                                                                               \
  el_t##_array *el_t##_array_new(typeof_size initial_capacity);                \
  int el_t##_array_push_back(el_t##_array *array, el_t item);                  \
  el_t el_t##_array_pop_back(el_t##_array *array);                             \
  int el_t##_array_push(el_t##_array *array, typeof_size idx, el_t item);      \
  el_t el_t##_array_pop(el_t##_array *array, typeof_size idx);                 \
  int el_t##_array_push_back_many(el_t##_array *array, el_t *items,            \
                                  typeof_size n);                              \
  int el_t##_array_pop_back_many(el_t##_array *array, typeof_size n);          \
  int el_t##_array_push_many(el_t##_array *array, el_t *items,                 \
                             typeof_size idx, typeof_size n);                  \
  int el_t##_array_pop_many(el_t##_array *array, typeof_size idx,              \
                            typeof_size n);

#define DYNC_ITER_ARRAY(array, iter_name_)                                     \
  for (typeof((array)->items) iter_name_ = (array)->items;                     \
       iter_name_ < &(array)->items[(array)->length]; iter_name_++)

#ifndef DYNC_IMPLEMENTATION
#define dync_array_implement_body(el_t, typeof_size)
#endif

#define DYNC_IMPLEMENTATION
#ifdef DYNC_IMPLEMENTATION
#define dync_array_implement_body(el_t, typeof_size)                           \
  el_t##_array *el_t##_array_new(typeof_size initial_capacity) {               \
    el_t *items = calloc(1, initial_capacity);                                 \
    el_t##_array *array = malloc(sizeof(el_t##_array));                        \
    array->items = items;                                                      \
    array->length = 0;                                                         \
    array->capacity = initial_capacity;                                        \
    return array;                                                              \
  }                                                                            \
                                                                               \
  int el_t##_array_push_back(el_t##_array *array, el_t item) {                 \
    if ((array)->capacity > (array)->length) {                                 \
      (array)->items[(array)->length] = item;                                  \
      (array)->length++;                                                       \
    } else {                                                                   \
      (array)->items = DYNC_REALLOC((array)->items, (array)->capacity * 2);    \
      (array)->capacity *= 2;                                                  \
      (array)->items[(array)->length] = item;                                  \
      (array)->length++;                                                       \
    }                                                                          \
    return 0;                                                                  \
  }                                                                            \
                                                                               \
  el_t el_t##_array_pop_back(el_t##_array *array) {                            \
    if ((array)->length <= 0)                                                  \
      return 0;                                                                \
                                                                               \
    el_t el = (array)->items[--(array)->length];                               \
    if ((DYNC_CLEAR_FREED))                                                    \
      (array)->items[(array)->length] = 0;                                     \
    return el;                                                                 \
  }                                                                            \
                                                                               \
  int el_t##_array_push(el_t##_array *array, typeof_size idx, el_t item) {     \
    if (idx >= (array)->length)                                                \
      return 1;                                                                \
                                                                               \
    if ((array)->capacity >= (array)->length) {                                \
      (array)->items = DYNC_REALLOC((array)->items, (array)->capacity * 2);    \
      (array)->capacity *= 2;                                                  \
    }                                                                          \
    DYNC_STRNCPY((char *)&(array)->items[idx + 1],                             \
                 (const char *)&(array)->items[idx],                           \
                 (array)->length - idx + 1);                                   \
    (array)->items[idx] = item;                                                \
    (array)->length++;                                                         \
    return 0;                                                                  \
  }                                                                            \
                                                                               \
  el_t el_t##_array_pop(el_t##_array *array, typeof_size idx) {                \
    if ((array)->length <= idx)                                                \
      return 0;                                                                \
                                                                               \
    el_t el = (array)->items[idx];                                             \
    --(array)->length;                                                         \
    DYNC_STRNCPY((char *)&(array)->items[idx],                                 \
                 (const char *)&(array)->items[idx + 1],                       \
                 (array)->length - idx);                                       \
    if ((DYNC_CLEAR_FREED))                                                    \
      (array)->items[(array)->length] = 0;                                     \
    return el;                                                                 \
  }                                                                            \
                                                                               \
  int el_t##_array_push_back_many(el_t##_array *array, el_t *items,            \
                                  typeof_size n) {                             \
    if ((array)->capacity > (array)->length + n - 1) {                         \
      DYNC_STRNCPY((char *)&(array)->items[(array)->length],                   \
                   (const char *)items, n);                                    \
      (array)->length += n;                                                    \
    } else {                                                                   \
      (array)->items = DYNC_REALLOC((array)->items, (array)->length + n);      \
      (array)->capacity *= (array)->length + n;                                \
      DYNC_STRNCPY((char *)&(array)->items[(array)->length],                   \
                   (const char *)items, n);                                    \
      (array)->length += n;                                                    \
    }                                                                          \
    return 0;                                                                  \
  }                                                                            \
                                                                               \
  int el_t##_array_pop_back_many(el_t##_array *array, typeof_size n) {         \
    if ((array)->length - n <= 0)                                              \
      return 1;                                                                \
                                                                               \
    (array)->length -= n;                                                      \
    if ((DYNC_CLEAR_FREED))                                                    \
      DYNC_MEMSET(&(array)->items[(array)->length], 0, n);                     \
    return 0;                                                                  \
  }                                                                            \
                                                                               \
  int el_t##_array_push_many(el_t##_array *array, el_t *items,                 \
                             typeof_size idx, typeof_size n) {                 \
    if (idx >= (array)->length)                                                \
      return 1;                                                                \
                                                                               \
    if ((array)->capacity >= (array)->length + n - 1) {                        \
      (array)->items = DYNC_REALLOC((array)->items, (array)->length + n);      \
      (array)->capacity *= (array)->length + n;                                \
    }                                                                          \
    DYNC_STRNCPY((char *)&(array)->items[idx + n],                             \
                 (const char *)&(array)->items[idx],                           \
                 (array)->length - idx + 1);                                   \
    DYNC_STRNCPY((char *)&(array)->items[idx], (const char *)items, n);        \
    (array)->length += n;                                                      \
    return 0;                                                                  \
  }                                                                            \
                                                                               \
  int el_t##_array_pop_many(el_t##_array *array, typeof_size idx,              \
                            typeof_size n) {                                   \
    if ((array)->length - n <= idx)                                            \
      return 1;                                                                \
                                                                               \
    (array)->length -= n;                                                      \
    DYNC_STRNCPY((char *)&(array)->items[idx],                                 \
                 (const char *)&(array)->items[idx + n],                       \
                 (array)->length - idx);                                       \
    if ((DYNC_CLEAR_FREED))                                                    \
      DYNC_MEMSET(&(array)->items[(array)->length], 0, n);                     \
    return 0;                                                                  \
  }
#endif

#endif // DYNC_ARRAY
