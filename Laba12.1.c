#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Функція для очищення буфера введення у разі помилки
void clear_buffer() {
    while (getchar() != '\n');
}

int main() {
    int n = 0;
    
    printf("--- Завдання: Варіант 10 ---\n");
    
    // Введення розміру масиву із захистом від некоректних даних
    while (1) {
        printf("Введіть кількість елементів масиву (n > 0): ");
        if (scanf("%d", &n) != 1) {
            printf("Помилка: введіть ціле число!\n");
            clear_buffer();
        } else if (n <= 0) {
            printf("Помилка: кількість елементів має бути більшою за 0!\n");
        } else {
            break; // Дані введено коректно
        }
    }

    // Виділення пам'яті під динамічні масиви
    double *original_array = (double*)malloc(n * sizeof(double));
    double *modified_array = (double*)malloc(n * sizeof(double));

    if (original_array == NULL || modified_array == NULL) {
        printf("Помилка виділення пам'яті!\n");
        return 1;
    }

    // Введення елементів масиву із захистом
    printf("\nВведення елементів масиву (дійсні числа):\n");
    for (int i = 0; i < n; i++) {
        while (1) {
            printf("a[%d] = ", i + 1);
            if (scanf("%lf", &original_array[i]) != 1) {
                printf("Помилка: введіть дійсне число!\n");
                clear_buffer();
            } else {
                break;
            }
        }
    }

    // Створення модифікованого масиву (заміна від'ємних елементів їхніми квадратами)
    for (int i = 0; i < n; i++) {
        if (original_array[i] < 0) {
            modified_array[i] = original_array[i] * original_array[i];
        } else {
            modified_array[i] = original_array[i];
        }
    }

    // Перевірка, чи є модифікована послідовність незростаючою
    bool is_non_increasing = true;
    for (int i = 1; i < n; i++) {
        if (modified_array[i] > modified_array[i - 1]) {
            is_non_increasing = false;
            break;
        }
    }

    // Обчислення результату залежно від виконання умови
    if (is_non_increasing) {
        double sum = 0;
        for (int i = 0; i < n; i++) {
            sum += original_array[i];
        }
        printf("\nМодифікована послідовність є незростаючою.\n");
        printf("Сума елементів вихідного масиву = %.4lf\n", sum);
    } else {
        double product = 1;
        for (int i = 0; i < n; i++) {
            product *= original_array[i];
        }
        printf("\nМодифікована послідовність НЕ є незростаючою.\n");
        printf("Добуток елементів вихідного масиву = %.4lf\n", product);
    }

    // Звільнення динамічної пам'яті
    free(original_array);
    free(modified_array);

    return 0;
}