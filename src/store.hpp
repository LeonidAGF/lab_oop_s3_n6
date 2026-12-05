#pragma once
#include "criterion.hpp"
#include <vector>
#include <unordered_map>
#include <memory>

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
#define ull unsigned long long

class GoodsStore {
    std::unordered_map<ull ,std::shared_ptr<Goods>>store;
public:
    virtual ~GoodsStore() = default;
    virtual void create();
    virtual Goods find();
    virtual void update();
    virtual void delete_item();
    virtual std::vector<Goods>find(const GoodsCriterion& c);
    virtual std::size_t col_items(const GoodsCriterion& c);
    virtual std::size_t sum_stock_items(const GoodsCriterion& c);
    virtual std::vector<Goods> top_by_criterion(const GoodsCriterion& c, std::size_t n);
    virtual void delete_item(const GoodsCriterion& c);
};



class SupplyStore {
    std::unordered_map<ull,std::shared_ptr<Supply>>store;
public:
    virtual ~SupplyStore() = default;
    virtual void create();
    virtual Goods find();
    virtual void updte();
    virtual void delete_item();
    virtual std::vector<Supply>find(const SupplyCriterion& c);
    virtual std::size_t col_items(const SupplyCriterion& c);
    virtual std::size_t sum_col_items(const SupplyCriterion& c);
    virtual std::vector<Supply> top_by_criterion(const SupplyCriterion& c, std::size_t n);
    virtual void delete_item(const SupplyCriterion& c);
};

class StoreStore {
    std::unordered_map<ull,std::shared_ptr<Store>>store;
public:
    virtual ~StoreStore() = default;
    virtual void create();
    virtual Store find();
    virtual void update();
    virtual void delete_item();
    virtual std::vector<Store>find(const StoreCriterion& c);
    virtual std::size_t col_items(const StoreCriterion& c);
    virtual std::vector<Store> top_by_criterion(const StoreCriterion& c, std::size_t n);
    virtual void delete_item(const StoreCriterion& c);
};