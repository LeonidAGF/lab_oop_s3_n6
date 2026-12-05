#pragma once
#include "store.hpp"
#include "criterion.hpp"
#include <vector>
#include <algorithm>

class GoodsService {
    GoodsStore& store_;
public:
    explicit GoodsService(GoodsStore& store) : store_(store) {}
    void create(const Goods& g);
    void update(const Goods& g);
    void remove(ull id);
    void remove_by(const GoodsCriterion& c);
    const Goods* find(ull id) const;
    std::vector<Goods> find_by(const GoodsCriterion& c) const;
    std::size_t count_by(const GoodsCriterion& c) const;
    ull sum_stock_by(const GoodsCriterion& c) const;
    std::vector<Goods> top_n_by_stock(std::size_t n) const;
};

class SupplyService {
    SupplyStore& store_;
    const SupplyFactoryRegistry& registry_;
public:
    SupplyService(SupplyStore& store, const SupplyFactoryRegistry& registry);
    void create(const std::string& type, ull id, ull goodId, ull storeId, ull col);
    void remove(ull id);
    void remove_by(const SupplyCriterion& c);
    const Supply* find(ull id) const;
    std::vector<const Supply*> find_by(const SupplyCriterion& c) const;
    std::size_t count_by(const SupplyCriterion& c) const;
    ull sum_col_by(const SupplyCriterion& c) const;
    std::vector<const Supply*> top_n_by_col(std::size_t n) const;
};

class StoreService {
    StoreStore& store_;
public:
    explicit StoreService(StoreStore& store) : store_(store) {}
    void create(const Store& s);
    void update(const Store& s);
    void remove(ull id);
    void remove_by(const StoreCriterion& c);
    const Store* find(ull id) const;
    std::vector<Store> find_by(const StoreCriterion& c) const;
    std::size_t count_by(const StoreCriterion& c) const;
    std::vector<Store> top_n_by_id(std::size_t n) const;
};