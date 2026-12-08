#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Прототипы функций
double* full_elements(double *ptr_array, int size);
double* calc_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);

int main(void) {
    double *ptr_array = NULL;
    double *result_array = NULL; 
    int size = 0;

    srand((unsigned)time(NULL));

    printf("Введите размер массива > ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Некорректный размер.\n");
        return -1;
    }

    // Выделение памяти
    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    // Заполнение массива
    full_elements(ptr_array, size);
    
    printf("\n--- Исходный массив ---\n");
    put_elements(ptr_array, size);

 
    result_array = calc_elements(ptr_array, size);
    if (result_array == NULL) {
        puts("error");
        free(ptr_array); 
        return -1;
    }

    printf("\n--- Преобразованный массив ---\n");
    put_elements(result_array, size);

   
    free(ptr_array);
    free(result_array);
    
    printf("\nПамять успешно очищена.\n");

    return 0;
}

double* full_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;
    
    for (int i = 0; i < size; i++) {
        // Генерируем целое число от 0 до RAND_MAX, 
    
        ptr_array[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    return ptr_array;
}

// Функция печати элементов массива
int put_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return -1;

    for (int i = 0; i < size; i++) {
        // Выводим с точностью до 4 знаков для наглядности
        printf("Элемент [%d]: %+.4lf\n", i, ptr_array[i]); 
    }
    return 0;
}


double* calc_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;

    double *new_array = (double*)malloc(size * sizeof(double));
    if (new_array == NULL) {
        return NULL; 
    }


    for (int i = 0; i < size; i++) {
        new_array[i] = ptr_array[i] * ptr_array[i] * ptr_array[i]; 
    }

    return new_array;
}
