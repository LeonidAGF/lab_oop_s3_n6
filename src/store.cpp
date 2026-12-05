#include "store.hpp"

void GStore::add(const Goods& g) {
    data[g.get_id()] = std::make_unique<Goods>(g);
}

Goods* GStore::find(ull id) {
    auto it = data.find(id);
    return (it != data.end() ? it->second.get() : nullptr);
}

const Goods* GStore::find(ull id) const {
    auto it = data.find(id);
    return (it != data.end() ? it->second.get() : nullptr);
}

void GStore::update(const Goods& g) {
    auto it = data.find(g.get_id());
    if (it != data.end()) {
        *it->second = g;
    }
}

void GStore::delete_item(ull id) {
    data.erase(id);
}

std::vector<Goods> GStore::get_all() const {
    std::vector<Goods> result;
    for (const auto& el : data) {
        result.push_back(*el.second);
    }
    return result;
}

void SuStore::add(std::unique_ptr<Supply> g) {
    ull id = g->getId();
    data[id] = std::move(g);
}

const Supply* SuStore::find(ull id) const {
    auto it = data.find(id);
    return (it != data.end() ? it->second.get() : nullptr);
}

void SuStore::delete_item(ull id) {
    data.erase(id);
}

std::vector<const Supply*> SuStore::get_all() const {
    std::vector<const Supply*> result;
    for (const auto& el : data) {
        result.push_back(el.second.get());
    }
    return result;
}

void StStore::add(const Store& g) {
    data[g.get_id()] = std::make_unique<Store>(g);
}

Store* StStore::find(ull id) {
    auto it = data.find(id);
    return (it != data.end() ? it->second.get() : nullptr);
}

const Store* StStore::find(ull id) const {
    auto it = data.find(id);
    return (it != data.end() ? it->second.get() : nullptr);
}

void StStore::update(const Store& g) {
    auto it = data.find(g.get_id());
    if (it != data.end()) {
        *it->second = g;
    }
}

void StStore::delete_item(ull id) {
    data.erase(id);
}

std::vector<Store> StStore::get_all() const {
    std::vector<Store> result;
    for (const auto& el : data) {
        result.push_back(*el.second);
    }
    return result;
}

void SupplyFactoryRegistry::registerFactory(std::string name, std::unique_ptr<SupplyFactory> f) {
    factories_[std::move(name)] = std::move(f);
}

std::vector<std::string> SupplyFactoryRegistry::getTypes() const {
    std::vector<std::string> types;
    for (const auto& [name, _] : factories_) {
        types.push_back(name);
    }
    return types;
}

std::unique_ptr<Supply> SupplyFactoryRegistry::create(const std::string& type, ull id, ull goodId, ull storeId, ull col) const {
    return factories_.at(type)->create(id, goodId, storeId, col);
}