#pragma once
#include "objects.hpp"
#include <vector>
#include <memory>
#include <map>
#include <string>

using ull = unsigned long long;

class GoodsStore {
public:
    virtual ~GoodsStore() = default;
    virtual void add(const Goods& g) = 0;
    virtual Goods* find(ull id) = 0;
    virtual const Goods* find(ull id) const = 0;
    virtual void update(const Goods& g) = 0;
    virtual void delete_item(ull id) = 0;
    virtual std::vector<Goods> get_all() const = 0;
};

class SupplyStore {
public:
    virtual ~SupplyStore() = default;
    virtual void add(std::unique_ptr<Supply> g) = 0;
    virtual const Supply* find(ull id) const = 0;
    virtual void delete_item(ull id) = 0;
    virtual std::vector<const Supply*> get_all() const = 0;
};

class StoreStore {
public:
    virtual ~StoreStore() = default;
    virtual void add(const Store& g) = 0;
    virtual Store* find(ull id) = 0;
    virtual const Store* find(ull id) const = 0;
    virtual void update(const Store& g) = 0;
    virtual void delete_item(ull id) = 0;
    virtual std::vector<Store> get_all() const = 0;
};

class GStore final : public GoodsStore {
    std::map<ull, std::unique_ptr<Goods>> data;
public:
    void add(const Goods& g) override;
    Goods* find(ull id) override;
    const Goods* find(ull id) const override;
    void update(const Goods& g) override;
    void delete_item(ull id) override;
    std::vector<Goods> get_all() const override;
};

class SuStore final : public SupplyStore {
    std::map<ull, std::unique_ptr<Supply>> data;
public:
    void add(std::unique_ptr<Supply> g) override;
    const Supply* find(ull id) const override;
    void delete_item(ull id) override;
    std::vector<const Supply*> get_all() const override;
};

class StStore final : public StoreStore {
    std::map<ull, std::unique_ptr<Store>> data;
public:
    void add(const Store& g) override;
    Store* find(ull id) override;
    const Store* find(ull id) const override;
    void update(const Store& g) override;
    void delete_item(ull id) override;
    std::vector<Store> get_all() const override;
};

class SupplyFactoryRegistry {
    std::map<std::string, std::unique_ptr<SupplyFactory>> factories_;
public:
    void registerFactory(std::string name, std::unique_ptr<SupplyFactory> f);
    std::vector<std::string> getTypes() const;
    std::unique_ptr<Supply> create(const std::string& type, ull id, ull goodId, ull storeId, ull col) const;
};