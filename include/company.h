/* Petrov Egor
    файл создаваемый основные структуры 
    и объявляющий основные функции */
#ifndef COMPANY_H
#define COMPANY_H

// Структура для адреса
typedef struct {
    char postCode[20];
    char country[50];
    char region[50];
    char district[50];
    char city[50];
    char street[100];
    char house[20];
    char apartment[20];
} Address;

// Структура для международной компании
typedef struct {
    char name[100];
    char website[100];
    Address address;
    int existingYears;        // продолжительность пребывания на мировом рынке (в годах)
    int employeesCount;        // количество сотрудников
    int europianShops;     // количество филиалов в Европе
} Company;

// Функции для работы с компаниями
int isEmployeesMoreThan(Company company, int threshold);

// Функции для работы с файлами
int saveCompaniesToFile(const char *filename, Company companies[], int count);
int loadCompaniesFromFile(const char *filename, Company companies[], int max_count);
int filterAndSaveCompanies(const char *input_filename, const char *output_filename, int threshold);

#endif // COMPANY_H