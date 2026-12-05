#include "service.hpp"

void GoodsService::create(const Goods& g) {
    store_.add(g);
}

void GoodsService::update(const Goods& g) {
    store_.update(g);
}

void GoodsService::remove(ull id) {
    store_.delete_item(id);
}

void GoodsService::remove_by(const GoodsCriterion& c) {
    for (const auto& g : store_.get_all()) {
        if (c.matches(g)) {
            store_.delete_item(g.get_id());
        }
    }
}

const Goods* GoodsService::find(ull id) const {
    return store_.find(id);
}

std::vector<Goods> GoodsService::find_by(const GoodsCriterion& c) const {
    std::vector<Goods> result;
    for (const auto& g : store_.get_all()) {
        if (c.matches(g))
            result.push_back(g);
    }
    return result;
}

std::size_t GoodsService::count_by(const GoodsCriterion& c) const {
    std::size_t n = 0;
    for (const auto& g : store_.get_all()) {
        if (c.matches(g))
            ++n;
    }
    return n;
}

ull GoodsService::sum_stock_by(const GoodsCriterion& c) const {
    ull sum = 0;
    for (const auto& g : store_.get_all()) {
        if (c.matches(g))
            sum += g.get_stock();
    }
    return sum;
}

std::vector<Goods> GoodsService::top_n_by_stock(std::size_t n) const {
    auto all = store_.get_all();
    std::sort(all.begin(), all.end(), [](const Goods& a, const Goods& b) {return a.get_stock() > b.get_stock(); });
    if (all.size() > n)
        all.resize(n);
    return all;
}

SupplyService::SupplyService(SupplyStore& store, const SupplyFactoryRegistry& registry): store_(store), registry_(registry) {}

void SupplyService::create(const std::string& type, ull id, ull goodId, ull storeId, ull col) {
    store_.add(registry_.create(type, id, goodId, storeId, col));
}

void SupplyService::remove(ull id) {
    store_.delete_item(id);
}

void SupplyService::remove_by(const SupplyCriterion& c) {
    for (const Supply* s : store_.get_all()) {
        if (c.matches(*s)) {
            store_.delete_item(s->getId());
        }
    }
}

const Supply* SupplyService::find(ull id) const {
    return store_.find(id);
}

std::vector<const Supply*> SupplyService::find_by(const SupplyCriterion& c) const {
    std::vector<const Supply*> result;
    for (const Supply* s : store_.get_all()) {
        if (c.matches(*s)) result.push_back(s);
    }
    return result;
}

std::size_t SupplyService::count_by(const SupplyCriterion& c) const {
    std::size_t n = 0;
    for (const Supply* s : store_.get_all()) {
        if (c.matches(*s)) 
            ++n;
    }
    return n;
}

ull SupplyService::sum_col_by(const SupplyCriterion& c) const {
    ull sum = 0;
    for (const Supply* s : store_.get_all()) {
        if (c.matches(*s)) 
            sum += s->getCol();
    }
    return sum;
}

std::vector<const Supply*> SupplyService::top_n_by_col(std::size_t n) const {
    auto all = store_.get_all();
    std::sort(all.begin(), all.end(), [](const Supply* a, const Supply* b) {return a->getCol() > b->getCol();});
    if (all.size() > n)
        all.resize(n);
    return all;
}

void StoreService::create(const Store& s) {
    store_.add(s);
}

void StoreService::update(const Store& s) {
    store_.update(s);
}

void StoreService::remove(ull id) {
    store_.delete_item(id);
}

void StoreService::remove_by(const StoreCriterion& c) {
    for (const auto& s : store_.get_all()) {
        if (c.matches(s)) {
            store_.delete_item(s.get_id());
        }
    }
}

const Store* StoreService::find(ull id) const {
    return store_.find(id);
}

std::vector<Store> StoreService::find_by(const StoreCriterion& c) const {
    std::vector<Store> result;
    for (const auto& s : store_.get_all()) {
        if (c.matches(s)) 
            result.push_back(s);
    }
    return result;
}

std::size_t StoreService::count_by(const StoreCriterion& c) const {
    std::size_t n = 0;
    for (const auto& s : store_.get_all()) {
        if (c.matches(s))
            ++n;
    }
    return n;
}

std::vector<Store> StoreService::top_n_by_id(std::size_t n) const {
    auto all = store_.get_all();
    std::sort(all.begin(), all.end(), [](const Store& a, const Store& b) {return a.get_id() > b.get_id();});
    if (all.size() > n) 
        all.resize(n);
    return all;
}