#pragma once
#include <string>
#include <vector>
#include "TravelAgency.h"

// Производный класс (наследник) от базового TravelAgency
class ExcursionTour : public TravelAgency 
{
private:
    int excursionsCount;   // Количество включенных экскурсий
    double excursionPrice; // Цена за одну экскурсию
    bool hasGuide;         // Наличие персонального гида

public:
    ExcursionTour();
    ExcursionTour(std::string c, int n, double p, int exCount, double exPrice, bool guide);
    ~ExcursionTour();

    // Переопределение метода вывода информации
    void print() const;

    // Методы наследника
    double calculateTotalCost() const;
    void addExcursion(int count);
    bool isIntensive() const;

    int getExcursionsCount() const { return excursionsCount; }
    double getExcursionPrice() const { return excursionPrice; }
    bool getHasGuide() const { return hasGuide; }
};

void saveDetailsReport(const std::vector<ExcursionTour>& details);