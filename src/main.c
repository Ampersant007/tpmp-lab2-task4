#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "../include/company.h"

#define INPUT_FILE "companies.txt"
#define OUTPUT_FILE "filtered_companies.txt"

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    Company companies[100];
        
    filterAndSaveCompanies(INPUT_FILE, OUTPUT_FILE, 10000);
    
    return 0;
}