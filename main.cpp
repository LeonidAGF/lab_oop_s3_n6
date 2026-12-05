#include <iostream>
#include <string>
#include "service.hpp"

int main() {

    GStore goodsStore;
    SuStore supplyStore;
    StStore storeStore;

    SupplyFactoryRegistry factoryRegistry;
    factoryRegistry.registerFactory("Regular", std::make_unique<RegularSupplyFactory>());
    factoryRegistry.registerFactory("Fast", std::make_unique<FastSupplyFactory>());

    GoodsCriterionRegistry goodsCriteria;
    goodsCriteria.registerCriterion("Категория=Электроника", std::make_unique<CategorySelector>("Электроника"));

    SupplyCriterionRegistry supplyCriteria;
    supplyCriteria.registerCriterion("50", std::make_unique<ColSelector>(50));

    StoreCriterionRegistry storeCriteria;
    storeCriteria.registerCriterion("Адрес содержит Москва", std::make_unique<NameSelector>("Москва"));

    GoodsService goodsSvc(goodsStore);
    SupplyService supplySvc(supplyStore, factoryRegistry);
    StoreService storeSvc(storeStore);

    goodsSvc.create(Goods(1, "электрический самовар", "электроника", 10));
    goodsSvc.create(Goods(2, "печка", "Бытовая техника", 3));
    storeSvc.create(Store("street", 1));
    supplySvc.create("Regular", 1, 1, 1, 100);

    int main_choice = -1;
    while (main_choice != 0) {
        std::cout  << "1. Товары\n" << "2. Склады\n"<< "3. Поставки\n"<< "0. Выход\n" << "Выбор: ";
        std::cin >> main_choice;

        if (main_choice == 1) {
            int sub_choice = -1;
            while (sub_choice != 0) {
                std::cout << "1. Добавить\n" << "2. Найти по id\n"<< "3. Найти по критерию\n"<< "0. Назад\n"<< "Выбор: ";
                std::cin >> sub_choice;

                if (sub_choice == 1) {
                    ull id, stock; std::string name, cat;
                    std::cout << "id, Имя, Категория, Остаток: ";
                    std::cin >> id >> name >> cat >> stock;
                    goodsSvc.create(Goods(id, name, cat, stock));
                    std::cout << "Добавлено.\n";
                }
                else if (sub_choice == 2) {
                    ull id; std::cout << "id: "; std::cin >> id;
                    const Goods* g = goodsSvc.find(id);
                    if (g)
                        std::cout << "Найдено: " << g->get_name() << " (" << g->get_stock() << " шт)\n";
                    else 
                        std::cout << "Не найдено.\n";
                }
                else if (sub_choice == 3) {
                    auto names = goodsCriteria.getNames();
                    std::cout << "Доступные критерии:\n";
                    for (size_t i = 0; i < names.size(); ++i) {
                        std::cout << i + 1 << ". " << names[i] << "\n";
                    }
                    int idx; std::cout << "Номер критерия: "; std::cin >> idx;
                    if (idx >= 1 && idx <= (int)names.size()) {
                        const auto& crit = goodsCriteria.getCriterion(names[idx - 1]);
                        auto results = goodsSvc.find_by(crit);
                        std::cout << "Результаты (" << results.size() << "):\n";
                        for (const auto& g : results) {
                            std::cout << "  " << g.get_id() << " | " << g.get_name() << " | " << g.get_stock() << "\n";
                        }
                    }
                }
            }
        }

        else if (main_choice == 2) {
            int sub_choice = -1;
            while (sub_choice != 0) {
                std::cout<< "1. Добавить\n" << "2. Найти по id\n"<< "3. Найти по критерию\n"<< "0. Назад\n"<< "Выбор: ";
                std::cin >> sub_choice;

                if (sub_choice == 1) {
                    ull id; std::string addr;
                    std::cout << "id, Адрес: ";
                    std::cin >> id >> addr;
                    storeSvc.create(Store(addr, id));
                    std::cout << "Добавлено.\n";
                }
                else if (sub_choice == 2) {
                    ull id; std::cout << "id: "; std::cin >> id;
                    const Store* s = storeSvc.find(id);
                    if (s)
                        std::cout << "Найдено: " << s->get_addres() << "\n";
                    else
                        std::cout << "Не найдено.\n";
                }
                else if (sub_choice == 3) {
                    auto names = storeCriteria.getNames();
                    std::cout << "Доступные критерии:\n";
                    for (size_t i = 0; i < names.size(); ++i) 
                        std::cout << i + 1 << ". " << names[i] << "\n";
                    int idx; std::cout << "Номер критерия: "; std::cin >> idx;
                    if (idx >= 1 && idx <= (int)names.size()) {
                        const auto& crit = storeCriteria.getCriterion(names[idx - 1]);
                        auto results = storeSvc.find_by(crit);
                        std::cout << "Результаты (" << results.size() << "):\n";
                        for (const auto& s : results) {
                            std::cout << "  " << s.get_id() << " | " << s.get_addres() << "\n";
                        }
                    }
                }
            }
        }

        else if (main_choice == 3) {
            int sub_choice = -1;
            while (sub_choice != 0) {
                std::cout<< "1. Добавить\n"<< "2. Найти по id\n"<< "3. Найти по критерию\n"<< "0. Назад\n"<< "Выбор: ";
                std::cin >> sub_choice;

                if (sub_choice == 1) {
                    auto types = factoryRegistry.getTypes();
                    std::cout << "Доступные виды:\n";
                    for (size_t i = 0; i < types.size(); ++i) 
                        std::cout << i + 1 << ". " << types[i] << "\n";

                    int t_idx; std::cout << "Номер вида: "; std::cin >> t_idx;
                    ull id, gid, sid, col;
                    std::cout << "id поставки, id товара, id склада, Кол-во: ";
                    std::cin >> id >> gid >> sid >> col;

                    if (t_idx >= 1 && t_idx <= (int)types.size()) {
                        supplySvc.create(types[t_idx - 1], id, gid, sid, col);
                        std::cout << "Добавлено.\n";
                    }
                }
                else if (sub_choice == 2) {
                    ull id; std::cout << "id: "; std::cin >> id;
                    const Supply* s = supplySvc.find(id);
                    if (s) 
                        std::cout << "Найдено: " << s->getTypeName() << " (Кол-во: " << s->getCol() << ")\n";
                    else std::cout << "Не найдено.\n";
                }
                else if (sub_choice == 3) {
                    auto names = supplyCriteria.getNames();
                    std::cout << "Доступные критерии:\n";
                    for (size_t i = 0; i < names.size(); ++i)
                        std::cout << i + 1 << ". " << names[i] << "\n";
                    int idx; std::cout << "Номер критерия: "; 
                    std::cin >> idx;
                    if (idx >= 1 && idx <= (int)names.size()) {
                        const auto& crit = supplyCriteria.getCriterion(names[idx - 1]);
                        auto results = supplySvc.find_by(crit);
                        std::cout << "Результаты (" << results.size() << "):\n";
                        for (const Supply* s : results) {
                            std::cout << "  " << s->getId() << " | " << s->getTypeName() << " | Кол-во: " << s->getCol() << "\n";
                        }
                    }
                }
            }
        }
    }

    return 0;
}