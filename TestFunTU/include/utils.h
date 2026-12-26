#ifndef UTILS_H
#define UTILS_H

#include <stddef.h>

#define MAX_BUFFER_SIZE 1024

typedef struct {
  int id;
  char name[50];
} User;

int add_numbers(int a, int b);
void print_user(const User *user);

#endif
