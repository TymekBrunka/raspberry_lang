#include <stddef.h>

#define DYNC_IMPLEMENTATION
#include <dynamic_c/dync_array.h>

dync_array_implement(char, int);

int main() {
#ifdef ARCH_64BIT
  printf("64 bit\n");
#endif
#ifdef ARCH_32BIT
  printf("32 bit\n");
#endif

  char_array* array = char_array_new(2);
  char_array_push_back(array, 'h');
  // char_array_push_back(array, 'a');
  // char_array_push_back(array, 'l');
  char_array_push_back(array, 'r');
  char_array_push_back(array, 'o');
  // char_array_push_back(array, 'o');
  // char_array_push_back(array, 'o');
  // char_array_push_back(array, 'o');
  char_array_push_many(array, "agexl", 1, 5);
  printf("%s\n", array->items);
  char_array_pop_many(array, 2, 3);

  char_array_push_back_many(array, "abc", 3);

  // char_array_pop_back(array);
  // char_array_pop_back(array);
  // char_array_pop_back(array);
  char_array_pop_back_many(array, 3);

  char_array_pop(array, 1);
  char_array_push(array, 1, 'e');

  printf("%s\n", array->items);
  DYNC_ITER_ARRAY(array, c) {
    printf("%c\n", *c);
  }
}
