cmake_minimum_required(VERSION 3.23)
project(Raspberry_lang VERSION 0.0.1)

message("> Checking for some compiler extensions")
include(CheckSourceCompiles)

# check_source_compiles(C [[
#   #include <stddef.h>
#   #define is_same_type(a, b)  __builtin_types_compatible_p(typeof(a), typeof(b))
#   #define is_pointer_or_array(p)  (__builtin_classify_type(p) == 5)
#   #define decay(p)  (&*__builtin_choose_expr(is_pointer_or_array(p), p, NULL))
#   #define is_pointer(p)  is_same_type(p, decay(p))
#
#   int main() {
#     int* a = 0;
#     is_pointer(a);
#   }
# ]] RPB_LANG_SCUFFED_REFLECTIONS)

check_source_compiles(C [[
  int interp_cgoto(unsigned char* code, int initval) {
    int pc = 0;
    int val = initval;

    DISPATCH();
    while (1) {
      do_halt:
        return val;
      do_inc:
        val++;
        DISPATCH();
      do_dec:
        val--;
        DISPATCH();
      do_mul2:
        val *= 2;
        DISPATCH();
      do_div2:
        val /= 2;
        DISPATCH();
      do_add7:
        val += 7;
        DISPATCH();
      do_neg:
        val = -val;
        DISPATCH();
    }
  }

  int main() {
    int a = 5;
    unsigned char b = 1;
    interp_cgoto(&b, a);
  }
]] RPB_LANG_HAS_COMPUTED_GOTOS)

set(RPB_LANG_BITNESS UNSUPPORTED)
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
  set(RPB_LANG_BITNESS ARCH_64BIT)
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
  set(RPB_LANG_BITNESS ARCH_32BIT)
else()
  math(EXPR RPB_LANG_ARCH_BITNESS "${CMAKE_SIZEOF_VOID_P} * 8")
  message(ERROR "No support for ${RPB_LANG_BITNESS} bit processors (only 32 and 64 bit processors are supported)")
endif()

add_executable(rpb_lang_main src/main.c)
target_include_directories(rpb_lang_main PRIVATE src)
target_compile_definitions(rpb_lang_main PRIVATE ${RPB_LANG_BITNESS})
