#include "../include/utils.h"

int add_numbers(int a, int b) {
  int result = a+b;
  return result;
}

float fahr(int celsius) {
  float result = celsius/(5.0/9.0)+32.0;
  return result;
}

float celsius(int fahr) {
  float result = (5.0/9.0)*(fahr-32);
  return result;
}
