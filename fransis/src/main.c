#include "../include/fransis.h"
#include <limits.h>
#include <stdio.h>

int search_smallest(int arr[], int len) {
  int smallest = arr[0];
  int smallest_index = 0;
  for (int i = 0; i < len; i++) {
    if (arr[i] < smallest) {
      smallest = arr[i];
      smallest_index = i;
    }
  }
  return smallest_index;
}

void sorting_arr(int arr[], int len) {
  int new_arr[len];
  int copied_arr[len];
  for (int i = 0; i < len; i++) {
    copied_arr[i] = arr[i];
  }
  for (int i = 0; i < len; i++) {
    int smallest_index = search_smallest(copied_arr, len);
    new_arr[i] =
        copied_arr[smallest_index]; // Записываем само число, а не индекс
    copied_arr[smallest_index] =
        INT_MAX; // Заменяем использованное число на максимум
  }
  for (int i = 0; i < len; i++) {
    arr[i] = new_arr[i];
  }
}

int main(void) {
  int arr[5] = {
      2, 4, 5, 20, 7,
  };
  int len_arr = sizeof(arr) / sizeof(arr[0]);

  sorting_arr(arr, len_arr);
  for (int i = 0; i < len_arr; i++) {
    printf("%d ", arr[i]);
  }
}
