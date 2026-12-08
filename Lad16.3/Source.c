#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Прототипы функций (из лаб. 14)
double* full_elements(double *ptr_array, int size);
double* calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);


int delete_k(double* ptr_arr, int size, int k);

int delete_negative(double* ptr_arr, int size);

int main(void) {
    double *ptr_array = NULL;
    int size = 0;

    srand((unsigned)time(NULL));

    printf("Введите размер массива > ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Некорректный размер.\n");
        return -1;
    }

    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

  
    full_elements(ptr_array, size);
    printf("\n--- Исходный массив ---\n");
    put_elements(ptr_array, size);

    int k;
    printf("\nВведите индекс (номер) элемента для удаления (от 0 до %d): ", size - 1);
    scanf("%d", &k);

    if (k >= 0 && k < size) {
        size = delete_k(ptr_array, size, k);
        printf("\n--- Массив после удаления элемента с индексом %d ---\n", k);
        put_elements(ptr_array, size);
    } else {
        printf("Ошибка: неверный индекс.\n");
    }

    free(ptr_array);
    printf("\nПамять успешно очищена.\n");

    return 0;
}



double* full_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;
    for (int i = 0; i < size; i++) {
        // Числа от -1.0 до 1.0
        ptr_array[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    return ptr_array;
}

int put_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return -1;
    for (int i = 0; i < size; i++) {
        printf("[%d]: %+.4lf  ", i, ptr_array[i]);
        if ((i + 1) % 5 == 0) printf("\n"); // Перенос строки каждые 5 элементов
    }
    if (size % 5 != 0) printf("\n");
    return 0;
}

double* calc_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;
    double *new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) return NULL;
    for (int i = 0; i < size; i++) {
        new_array[i] = ptr_array[i] * ptr_array[i]; // Возведение в квадрат
    }
    return new_array;
}

// Вариант 1. Удаление элемента с заданным номером
int delete_k(double* ptr_arr, int size, int k) {
    if (ptr_arr == NULL || k < 0 || k >= size) return size; // Защита

    int n = size - 1;
    // Сдвигаем все элементы влево, начиная с индекса k
    for (int i = k; i < (size - 1); i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }
    return n; // Возвращаем новый размер
}

int delete_negative(double* ptr_arr, int size) {
    if (ptr_arr == NULL) return size;

    int new_size = 0;
    for (int i = 0; i < size; i++) {
        if (ptr_arr[i] >= 0) {
            ptr_arr[new_size] = ptr_arr[i];
            new_size++;
        }
    }
    return new_size; 
}
