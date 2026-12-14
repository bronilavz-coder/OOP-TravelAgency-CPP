#pragma once
#include <string>
#include <vector>

class TravelAgency 
{
    std::string country;    // Страна
    int nights;             // Ночи
    double cost;            // Стоимость

public:
    TravelAgency();
    TravelAgency(std::string c, int n, double p);
    ~TravelAgency();

    void print() const;

    std::string getCountry() const { return country; }
    int getNights() const { return nights; }
    double getCost() const { return cost; }
};

void sortTours(std::vector<TravelAgency>& tours); //Сортировка Туров
void saveAllToursReport(const std::vector<TravelAgency>& tours); //Сохранение туров
double calculateAverageCost(const std::vector<TravelAgency>& tours); // Расчет ср.стоимости туров за одну ночь
