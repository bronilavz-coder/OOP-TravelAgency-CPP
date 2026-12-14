#include <iostream>
#include <string>
#include <vector>
#include <fstream>   
#include "TravelAgency.h"

using namespace std;

TravelAgency::TravelAgency() : country("Неизвестно"), nights(0), cost(0.0) {}
TravelAgency::TravelAgency(string c, int n, double p) : country(c), nights(n), cost(p) {}
TravelAgency::~TravelAgency() {}

void TravelAgency::print() const //Вывод путевки на экран
{
    string mesto = country;
    cout << mesto;

    size_t visual_len = mesto.length();
    if (visual_len < 25) 
    {
        size_t spaces_needed = 25 - visual_len;
        for (size_t i = 0; i < spaces_needed; i++) 
        {
            cout << " ";
        }
    }

    cout << nights << " н.";
    if (nights < 10) cout << " ";
    cout << "       ";
    cout << fixed;
    cout.precision(0);
    cout << cost << " руб.\n";
}

// Автоматическая сортировка каталога по алфавиту (Пузырёк)
void sortTours(vector<TravelAgency>& tours) 
{
    if (tours.empty()) return;
    for (size_t i = 0; i < tours.size() - 1; i++) 
    {
        for (size_t j = 0; j < tours.size() - i - 1; j++) 
        {
            if (tours[j].getCountry() > tours[j + 1].getCountry()) 
            {
                TravelAgency tmp = tours[j];
                tours[j] = tours[j + 1];
                tours[j + 1] = tmp;
            }
        }
    }
}

// Сохранение и форматирование таблицы в Блокнот
void saveAllToursReport(const vector<TravelAgency>& tours) 
{
    ofstream outFile("tours.txt", ios_base::out);
    if (outFile.is_open()) 
    {
        outFile << "====================================================\n";
        outFile << "  НАЗНАЧЕНИЕ           | СРОК        | СТОИМОСТЬ\n";
        outFile << "====================================================\n";

        outFile << fixed;
        outFile.precision(0);

        for (size_t i = 0; i < tours.size(); i++) 
        {
            outFile << "  ";
            outFile.width(20);
            outFile << left << tours[i].getCountry() << " | " << tours[i].getNights() << " н.    | " << tours[i].getCost() << " руб.\n";
        }
        outFile << "====================================================\n";

        if (!tours.empty()) 
        {
            outFile << "  Средняя стоимость ОДНОЙ НОЧИ отдыха: " << calculateAverageCost(tours) << " руб.\n";
            outFile << "====================================================\n";
        }

        outFile.close();
    }
}

// Функция подсчета средней стоимости одной ночи отдыха
double calculateAverageCost(const vector<TravelAgency>& tours) 
{
    if (tours.empty()) return 0.0;

    double totalCost = 0.0;
    int totalNights = 0;

    for (size_t i = 0; i < tours.size(); i++) {
        totalCost += tours[i].getCost();
        totalNights += tours[i].getNights();
    }

    if (totalNights == 0) return 0.0;
    return totalCost / totalNights;
}
