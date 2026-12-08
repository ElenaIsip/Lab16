#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Прототипы функций
double* full_elements(double *ptr_array, int size);
int put_elements(double *ptr_array, int size);
double* insert_after_positive(double* ptr_arr, int* size);

int main(void) {
    double *ptr_array = NULL;
    int size = 0;

    srand((unsigned)time(NULL));

    // 1. Ввод размера
    printf("Введите исходный размер массива > ");
    if (scanf("%d", &size) != 1 || size <= 0) {
        printf("Некорректный размер.\n");
        return -1;
    }

    // 2. Выделение памяти
    ptr_array = (double*)malloc(size * sizeof(double));
    if (ptr_array == NULL) {
        puts("error");
        return -1;
    }

    // 3. Заполнение (числами от -1 до 1, как в прошлом задании)
    full_elements(ptr_array, size);
    
    printf("\n--- Исходный массив ---\n");
    put_elements(ptr_array, size);

    // 4. Вставка элементов
    ptr_array = insert_after_positive(ptr_array, &size);

    if (ptr_array != NULL) {
        printf("\n--- Массив после вставки -999 ---\n");
        put_elements(ptr_array, size);
    } else {
        printf("Ошибка перевыделения памяти.\n");
    }

    // 5. Очистка памяти
    free(ptr_array);
    return 0;
}


double* full_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return NULL;
    for (int i = 0; i < size; i++) {
        ptr_array[i] = ((double)rand() / RAND_MAX) * 2.0 - 1.0;
    }
    return ptr_array;
}

int put_elements(double *ptr_array, int size) {
    if (ptr_array == NULL) return -1;
    for (int i = 0; i < size; i++) {
        printf("%+.2lf ", ptr_array[i]);
        if ((i + 1) % 8 == 0) printf("\n");
    }
    printf("\n");
    return 0;
}

// Функция вставки -999 после каждого положительного
double* insert_after_positive(double* ptr_arr, int* size) {
    if (ptr_arr == NULL || size == NULL) return NULL;

    // 1. Считаем, сколько положительных элементов (столько раз вставим -999)
    int count_positive = 0;
    for (int i = 0; i < *size; i++) {
        if (ptr_arr[i] > 0) {
            count_positive++;
        }
    }

    if (count_positive == 0) {
        return ptr_arr;
    }

    // 2. Вычисляем новый размер и выделяем память (один раз!)
    int new_size = *size + count_positive;
    double* new_arr = (double*)realloc(ptr_arr, new_size * sizeof(double));
    
    if (new_arr == NULL) {
        return ptr_arr; // Если не удалось, возвращаем старый (чтобы не потерять данные)
    }
    
    ptr_arr = new_arr;

    // 3. Заполняем массив С КОНЦА (чтобы не затереть данные при сдвиге)
    int old_i = *size - 1;     
    int new_i = new_size - 1;   

    while (old_i >= 0) {
        ptr_arr[new_i] = ptr_arr[old_i]; 
        new_i--;
        if (ptr_arr[old_i] > 0) {
            ptr_arr[new_i] = -999.0;
            new_i--;
        }
        old_i--;
    }

  
    *size = new_size; 

    return ptr_arr;
}
