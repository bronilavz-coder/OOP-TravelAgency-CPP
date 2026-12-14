// Практическая работа №5 (Проект PR5Z1): Наследование.
// Просмотр подробностей тура (Мать -> Наследник), добавление и удаление туров.

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <clocale>
#include <windows.h>
#include "TravelAgency.h"
#include "ExcursionTour.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    vector<TravelAgency> tours;
    vector<ExcursionTour> details;
    int command = 0;

    // Чтения файла туров
    ifstream inFile("tours.txt");
    if (inFile.is_open()) {
        string s;
        getline(inFile, s);
        getline(inFile, s);
        getline(inFile, s);

        while (getline(inFile, s)) {
            if (s.find("====") != string::npos || s.length() < 10) {
                break;
            }

            string destPart = s.substr(2, 20);
            while (!destPart.empty() && destPart.back() == ' ') {
                destPart.pop_back();
            }

            size_t pos1 = s.find("|");
            string s1 = s.substr(pos1 + 1);
            size_t pos2 = s1.find("|");
            string nightsPart = s1.substr(0, pos2);
            int nights = stoi(nightsPart);

            string s2 = s1.substr(pos2 + 1);
            double cost = stod(s2);

            tours.push_back(TravelAgency(destPart, nights, cost));
        }
        inFile.close();
        sortTours(tours);
    }

    // Чтение файла подробности
    ifstream inDet("tour_details.txt");
    if (inDet.is_open()) {
        string s;
        while (getline(inDet, s)) {
            if (s.empty()) continue;
            size_t p1 = s.find("|");
            string country = s.substr(0, p1);
            size_t p2 = s.find("|", p1 + 1);
            int exCount = stoi(s.substr(p1 + 1, p2 - p1 - 1));
            size_t p3 = s.find("|", p2 + 1);
            double exPrice = stod(s.substr(p2 + 1, p3 - p2 - 1));
            int guideFlag = stoi(s.substr(p3 + 1));

            for (size_t i = 0; i < tours.size(); i++) {
                if (tours[i].getCountry() == country) {
                    details.push_back(ExcursionTour(country, tours[i].getNights(), tours[i].getCost(), exCount, exPrice, guideFlag == 1));
                    break;
                }
            }
        }
        inDet.close();
    }


    // Интерактивный цикл главного меню программы
    while (command != 3) {
        cout << "\n====================================================\n";
        cout << "                ГЛАВНОЕ МЕНЮ ПРОГРАММЫ              \n";
        cout << "====================================================\n";
        cout << "  1. Показать туры\n";
        cout << "  2. Управление турами\n";
        cout << "  3. Выход из программы\n";
        cout << "====================================================\n";
        if (!tours.empty()) {
            cout << fixed; cout.precision(0);
            cout << "  Средняя стоимость ОДНОЙ НОЧИ отдыха: " << calculateAverageCost(tours) << " руб.\n";
            cout << "====================================================\n";
        }
        cout << "  Выберите действие (1-3): ";
        cin >> command;
        cin.ignore();

        // Блок 1: Информация туров
        if (command == 1) {
            int subCmd = 0;
            while (subCmd != 2) {
                if (tours.empty()) {
                    cout << "\n>>> Список туров пуст.\n";
                    break;
                }

                cout << "\n  --- ТЕКУЩИЙ КАТАЛОГ ТУРОВ (БАЗОВЫЙ СПИСОК) ---\n";
                cout << "====================================================\n";
                cout << "  №    НАЗНАЧЕНИЕ               СРОК        БАЗОВАЯ ЦЕНА\n";
                cout << "====================================================\n";
                for (size_t i = 0; i < tours.size(); i++) {
                    cout << "  [" << i + 1 << "] ";
                    tours[i].print();
                }
                cout << "====================================================\n";

                cout << "\n  --- ДЕЙСТВИЯ СО СПИСКОМ ---\n";
                cout << "  1. Посмотреть подробности тура\n";
                cout << "  2. <-- Вернуться в главное меню\n";
                cout << "  Выберите действие (1-2): ";
                cin >> subCmd;
                cin.ignore();

                if (subCmd == 1) {
                    int tourIdx;
                    cout << "  Введите номер тура (1-" << tours.size() << "): ";
                    cin >> tourIdx;
                    cin.ignore();

                    if (tourIdx >= 1 && tourIdx <= (int)tours.size()) {
                        string selectedCountry = tours[tourIdx - 1].getCountry();
                        bool found = false;

                        cout << "\n====================================================\n";
                        for (size_t i = 0; i < details.size(); i++) {
                            if (details[i].getCountry() == selectedCountry) {
                                details[i].print();
                                found = true;
                                break;
                            }
                        }

                        if (!found) {
                            cout << "  --- ОСНОВНАЯ ИНФОРМАЦИЯ  ---\n  ";
                            tours[tourIdx - 1].print();
                            cout << "  --- ПОДРОБНОСТИ ТУРА  ---\n";
                            cout << "  Подробности для этого тура пока не заполнены.\n";
                        }
                        cout << "====================================================\n";
                        cout << "  Нажмите Enter, чтобы продолжить...";
                        cin.get();
                    }
                    else {
                        cout << "\n>>> Неверный номер тура!\n";
                    }
                }
                else if (subCmd != 2) {
                    cout << "\n>>> Неверная команда!\n";
                }
            }
        }

        // Блок 2: Настройка тура
        else if (command == 2) {
            int manageCmd = 0;
            while (manageCmd != 4) {
                cout << "\n  --- УПРАВЛЕНИЕ ТУРАМИ ---\n";
                cout << "  1. Добавить новый тур\n";
                cout << "  2. Добавить подробности к существующему туру\n";
                cout << "  3. Удалить тур\n";
                cout << "  4. <-- Вернуться в главное меню\n";
                cout << "  Выберите действие (1-4): ";
                cin >> manageCmd;
                cin.ignore();

                // 2.1 Добавить новый тур
                if (manageCmd == 1) {
                    string dest;
                    int nights, exCount, guide;
                    double cost, exPrice;

                    cout << "\n--- ДОБАВЛЕНИЕ НОВОГО ТУРА ---\n";
                    cout << "  [Основные данные тура]\n";
                    cout << "  МЕСТО НАЗНАЧЕНИЯ (Страна/Город):       "; getline(cin, dest);
                    cout << "  КОЛИЧЕСТВО НОЧЕЙ:       "; cin >> nights;
                    cout << "  БАЗОВАЯ СТОИМОСТЬ:      "; cin >> cost;

                    cout << "  [Подробности тура]\n";
                    cout << "  КОЛИЧЕСТВО ЭКСКУРСИЙ:   "; cin >> exCount;
                    cout << "  ЦЕНА ОДНОЙ ЭКСКУРСИИ:   "; cin >> exPrice;
                    cout << "  ГИД (1 - да, 0 - нет):  "; cin >> guide;
                    cin.ignore();

                    tours.push_back(TravelAgency(dest, nights, cost));
                    details.push_back(ExcursionTour(dest, nights, cost, exCount, exPrice, guide == 1));

                    sortTours(tours);
                    saveAllToursReport(tours);
                    saveDetailsReport(details);
                    cout << "\n>>> Тур и его подробности успешно добавлены!\n";
                }

                // 2.2 Добавить подробности к уже имеющемуся базовому туру
                else if (manageCmd == 2) {
                    if (tours.empty()) {
                        cout << "\n>>> Список туров пуст, сначала добавьте тур.\n";
                    }
                    else {
                        cout << "\n--- ВЫБЕРИТЕ ТУР ДЛЯ ДОБАВЛЕНИЯ ПОДРОБНОСТЕЙ ---\n";
                        for (size_t i = 0; i < tours.size(); i++) {
                            cout << "  [" << i + 1 << "] ";
                            tours[i].print();
                        }

                        int idx;
                        cout << "  Введите номер тура (1-" << tours.size() << "): ";
                        cin >> idx;
                        cin.ignore();

                        if (idx >= 1 && idx <= (int)tours.size()) {
                            string targetCountry = tours[idx - 1].getCountry();
                            int targetNights = tours[idx - 1].getNights();
                            double targetCost = tours[idx - 1].getCost();

                            bool alreadyExists = false;
                            for (size_t i = 0; i < details.size(); i++) {
                                if (details[i].getCountry() == targetCountry) {
                                    alreadyExists = true;
                                    break;
                                }
                            }

                            if (alreadyExists) {
                                cout << "\n>>> У этого тура уже есть подробности!\n";
                            }
                            else {
                                int exCount, guide;
                                double exPrice;
                                cout << "\n  [Заполнение подробностей для: " << targetCountry << "]\n";
                                cout << "  КОЛИЧЕСТВО ЭКСКУРСИЙ:   "; cin >> exCount;
                                cout << "  ЦЕНА ОДНОЙ ЭКСКУРСИИ:   "; cin >> exPrice;
                                cout << "  ГИД (1 - да, 0 - нет):  "; cin >> guide;
                                cin.ignore();

                                details.push_back(ExcursionTour(targetCountry, targetNights, targetCost, exCount, exPrice, guide == 1));
                                saveDetailsReport(details);
                                cout << "\n>>> Подробности успешно привязаны к туру!\n";
                            }
                        }
                        else {
                            cout << "\n>>> Неверный номер тура!\n";
                        }
                    }
                }

                // 2.3 Удалить тур
                else if (manageCmd == 3) {
                    if (tours.empty()) {
                        cout << "\n>>> Каталог пуст, нечего удалять.\n";
                    }
                    else {
                        int delIdx;
                        cout << "\n  Введите номер тура для удаления (1-" << tours.size() << "): ";
                        cin >> delIdx;
                        cin.ignore();

                        if (delIdx >= 1 && delIdx <= (int)tours.size()) {
                            string targetCountry = tours[delIdx - 1].getCountry();

                            tours.erase(tours.begin() + (delIdx - 1));

                            for (size_t i = 0; i < details.size(); i++) {
                                if (details[i].getCountry() == targetCountry) {
                                    details.erase(details.begin() + i);
                                    break;
                                }
                            }

                            saveAllToursReport(tours);
                            saveDetailsReport(details);
                            cout << "\n>>> Тур успешно удален!\n";
                        }
                        else {
                            cout << "\n>>> Неверный номер тура!\n";
                        }
                    }
                }
            }
        }

        // Блок 3: Завершение работы программы
        else if (command == 3) {
            cout << "\n>>> Работа завершена. До свидания!\n";
        }
    }
    return 0;
}