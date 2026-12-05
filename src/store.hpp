#pragma once
#include "criterion.hpp"
#include <vector>
#include <unordered_map>

/*
class GoodsCriterion {
public:
    virtual ~GoodsCriterion() = default;
    virtual bool matches(const Goods& g) const = 0;
};

class SupplyCriterion {
public:
    virtual ~SupplyCriterion() = default;
    virtual bool matches(const Supply& s) const = 0;
};

class StoreCriterion {
public:
    virtual ~StoreCriterion() = default;
    virtual bool matches(const Store& s) const = 0;
};
*/


class GoodsStore {
    std::vector<Goods>store;
public:
    virtual ~GoodsStore() = default;
    void create();
    Goods find();
    void update();
    void delete_item();
    std::vector<Goods>find(const GoodsCriterion& c);
    std::size_t col_items(const GoodsCriterion& c);
    std::size_t sum_stock_items(const GoodsCriterion& c);
    std::vector<Goods> top_by_criterion(const GoodsCriterion& c, std::size_t n);
    void delete_item(const GoodsCriterion& c);
};

class SupplyStore {
    std::vector<Supply>store;
public:
    virtual ~SupplyStore() = default;
    void create();
    Goods find();
    void update();
    void delete_item();
    std::vector<Supply>find(const SupplyCriterion& c);
    std::size_t col_items(const SupplyCriterion& c);
    std::size_t sum_col_items(const SupplyCriterion& c);
    std::vector<Supply> top_by_criterion(const SupplyCriterion& c, std::size_t n);
    void delete_item(const SupplyCriterion& c);
};

class StoreStore {
    std::vector<Store>store;
public:
    virtual ~StoreStore() = default;
    void create();
    Store find();
    void update();
    void delete_item();
    std::vector<Store>find(const StoreCriterion& c);
    std::size_t col_items(const StoreCriterion& c);
    std::vector<Store> top_by_criterion(const StoreCriterion& c, std::size_t n);
    void delete_item(const StoreCriterion& c);
};