#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "ExcursionTour.h"

using namespace std;

ExcursionTour::ExcursionTour()
    : TravelAgency(), excursionsCount(0), excursionPrice(0.0), hasGuide(false) {}

ExcursionTour::ExcursionTour(string c, int n, double p, int exCount, double exPrice, bool guide)
    : TravelAgency(c, n, p), excursionsCount(exCount), excursionPrice(exPrice), hasGuide(guide) {}

ExcursionTour::~ExcursionTour() 
{
    cout << "  [Деструктор наследника] Удалены подробности тура: " << getCountry() << "\n";
}

// Переопределенный метод вывода
void ExcursionTour::print() const 
{
    cout << "  --- БАЗОВАЯ ИНФОРМАЦИЯ (без учета экскурсий) ---\n  ";
    TravelAgency::print();

    cout << "  --- ПОДРОБНОСТИ ТУРА  ---\n";
    cout << "  Количество экскурсий: " << excursionsCount << " шт.\n";
    cout << "  Цена за 1 экскурсию:  " << excursionPrice << " руб.\n";
    cout << "  Персональный гид:     " << (hasGuide ? "включен" : "нет") << "\n";
    cout << "  ИТОГОВАЯ СТОИМОСТЬ:   " << calculateTotalCost() << " руб.";
    if (isIntensive()) 
    {
        cout << " (Насыщенная программа!)";
    }
    cout << "\n";
}

// Расчет полной стоимости тура вместе со всеми экскурсиями
double ExcursionTour::calculateTotalCost() const 
{
    return getCost() + (excursionsCount * excursionPrice);
}

// Добавление новых экскурсий к туру
void ExcursionTour::addExcursion(int count) 
{
    if (count > 0) 
    {
        excursionsCount += count;
    }
}
// Проверка насыщенности программы (если экскурсий больше, чем ночей)
bool ExcursionTour::isIntensive() const 
{
    if (getNights() == 0) return false;
    return excursionsCount > getNights();
}

void saveDetailsReport(const vector<ExcursionTour>& details) {
    ofstream outFile("tour_details.txt", ios_base::out);
    if (outFile.is_open()) {
        for (size_t i = 0; i < details.size(); i++) {
            outFile << details[i].getCountry() << "|"
                << details[i].getExcursionsCount() << "|"
                << details[i].getExcursionPrice() << "|"
                << (details[i].getHasGuide() ? 1 : 0) << "\n";
        }
        outFile.close();
    }
}