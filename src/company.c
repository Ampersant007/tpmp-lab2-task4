#include <stdio.h>
#include <string.h>
#include "company.h"

// Проверка, больше ли количество сотрудников заданного порога
int isEmployeesMoreThan(Company company, int threshold) {
    return company.employeesCount > threshold;
}

// Сохранение компаний в файл
int saveCompaniesToFile(const char *filename, Company companies[], int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Ошибка открытия файла %s для записи!\n", filename);
        return 0;
    }
    
    fprintf(file, "%d\n", count); 
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", companies[i].name);
        fprintf(file, "%s\n", companies[i].website);
        fprintf(file, "%s\n", companies[i].address.postCode);
        fprintf(file, "%s\n", companies[i].address.country);
        fprintf(file, "%s\n", companies[i].address.region);
        fprintf(file, "%s\n", companies[i].address.district);
        fprintf(file, "%s\n", companies[i].address.city);
        fprintf(file, "%s\n", companies[i].address.street);
        fprintf(file, "%s\n", companies[i].address.house);
        fprintf(file, "%s\n", companies[i].address.apartment);
        fprintf(file, "%d\n", companies[i].existingYears);
        fprintf(file, "%d\n", companies[i].employeesCount);
        fprintf(file, "%d\n", companies[i].europianShops);
    }
    
    fclose(file);
    printf("Данные успешно сохранены в файл %s\n", filename);
    return 1;
}

// Загрузка компаний из файла 
int loadCompaniesFromFile(const char *filename, Company companies[], int max_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Ошибка открытия файла %s для чтения!\n", filename);
        return 0;
    }
    
    int count;
    if (fscanf(file, "%d\n", &count) != 1) {
        printf("Ошибка чтения количества компаний из файла!\n");
        fclose(file);
        return 0;
    }
    
    if (count > max_count) {
        printf("Количество компаний в файле (%d) превышает максимально допустимое (%d).\n", 
               count, max_count);
        count = max_count;
    }
    
    for (int i = 0; i < count; i++) {
        fscanf(file, " %[^\n]", companies[i].name);
        fscanf(file, " %[^\n]", companies[i].website);
        fscanf(file, " %[^\n]", companies[i].address.postCode);
        fscanf(file, " %[^\n]", companies[i].address.country);
        fscanf(file, " %[^\n]", companies[i].address.region);
        fscanf(file, " %[^\n]", companies[i].address.district);
        fscanf(file, " %[^\n]", companies[i].address.city);
        fscanf(file, " %[^\n]", companies[i].address.street);
        fscanf(file, " %[^\n]", companies[i].address.house);
        fscanf(file, " %[^\n]", companies[i].address.apartment);
        
        // Чтение числовых полей
        fscanf(file, "%d", &companies[i].existingYears);
        fscanf(file, "%d", &companies[i].employeesCount);
        fscanf(file, "%d", &companies[i].europianShops);
    }
    
    fclose(file);
    printf("Данные успешно загружены из файла %s\n", filename);
    return count;
}

// Фильтрация компаний и сохранение результатов в новый файл
int filterAndSaveCompanies(const char *input_filename, const char *output_filename, int threshold) {
    Company companies[100]; 
    int count = loadCompaniesFromFile(input_filename, companies, 100);
    
    if (count <= 0) {
        printf("Не удалось загрузить данные из файла %s\n", input_filename);
        return 0;
    }
    
    // Подсчет компаний, удовлетворяющих условию
    int filtered_count = 0;
    for (int i = 0; i < count; i++) {
        if (isEmployeesMoreThan(companies[i], threshold)) {
            filtered_count++;
        }
    }
    
    if (filtered_count == 0) {
        printf("Компании с количеством сотрудников больше %d не найдены.\n", threshold);
        return 0;
    }
    
    // Сохранение отфильтрованных компаний в новый файл
    FILE *file = fopen(output_filename, "w");
    if (file == NULL) {
        printf("Ошибка открытия файла %s для записи!\n", output_filename);
        return 0;
    }
    
    fprintf(file, "Международные компании с количеством сотрудников больше %d\n", threshold);
    fprintf(file, "========================================================\n\n");
    
    for (int i = 0; i < count; i++) {
        if (isEmployeesMoreThan(companies[i], threshold)) {
            fprintf(file, "Компания: %s\n", companies[i].name);
            fprintf(file, "Сайт: %s\n", companies[i].website);
            fprintf(file, "Адрес главного офиса:\n");
            fprintf(file, "  Почтовый индекс: %s\n", companies[i].address.postCode);
            fprintf(file, "  Страна: %s\n", companies[i].address.country);
            fprintf(file, "  Область: %s\n", companies[i].address.region);
            fprintf(file, "  Район: %s\n", companies[i].address.district);
            fprintf(file, "  Город: %s\n", companies[i].address.city);
            fprintf(file, "  Улица: %s\n", companies[i].address.street);
            fprintf(file, "  Дом: %s\n", companies[i].address.house);
            fprintf(file, "  Квартира: %s\n", companies[i].address.apartment);
            fprintf(file, "Продолжительность на рынке: %d лет\n", companies[i].existingYears);
            fprintf(file, "Количество сотрудников: %d\n", companies[i].employeesCount);
            fprintf(file, "Количество филиалов в Европе: %d\n", companies[i].europianShops);
            fprintf(file, "----------------------------------------\n\n");
        }
    }
    
    fclose(file);
    printf("Результаты фильтрации сохранены в файл %s\n", output_filename);
    printf("Найдено компаний: %d\n", filtered_count);
    
    return filtered_count;
}