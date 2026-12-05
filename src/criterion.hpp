#pragma once

#include "objects.hpp"
#include <string>
#include <vector>
#include <memory>
#include <map>

class GoodsCriterion {
public:
    virtual ~GoodsCriterion() = default;
    virtual bool matches(const Goods& g) const = 0;
    virtual std::string getName() const = 0;
};

class SupplyCriterion {
public:
    virtual ~SupplyCriterion() = default;
    virtual bool matches(const Supply& s) const = 0;
    virtual std::string getName() const = 0;
};

class StoreCriterion {
public:
    virtual ~StoreCriterion() = default;
    virtual bool matches(const Store& s) const = 0;
    virtual std::string getName() const = 0;
};

class CategorySelector final : public GoodsCriterion {
private:
    std::string category;
public:
    explicit CategorySelector(const std::string& category);
    bool matches(const Goods& g) const override;
    std::string getName() const override;
};

class ColSelector final : public SupplyCriterion {
    unsigned long long col;
public:
    explicit ColSelector(unsigned long long col_);
    bool matches(const Supply& s) const override;
    std::string getName() const override;
};

class NameSelector final : public StoreCriterion {
    std::string pattern;
public:
    explicit NameSelector(const std::string& pat);
    bool matches(const Store& s) const override;
    std::string getName() const override;
};

class GoodsCriterionRegistry {
    std::map<std::string, std::unique_ptr<GoodsCriterion>> criteria_;
public:
    virtual ~GoodsCriterionRegistry() = default;
    virtual void registerCriterion(std::string name, std::unique_ptr<GoodsCriterion> c);
    virtual std::vector<std::string> getNames() const;
    virtual const GoodsCriterion& getCriterion(const std::string& name) const;
};

class SupplyCriterionRegistry {
    std::map<std::string, std::unique_ptr<SupplyCriterion>> criteria_;
public:
    virtual ~SupplyCriterionRegistry() = default;
    virtual void registerCriterion(std::string name, std::unique_ptr<SupplyCriterion> c);
    virtual std::vector<std::string> getNames() const;
    virtual const SupplyCriterion& getCriterion(const std::string& name) const;
};

class StoreCriterionRegistry {
    std::map<std::string, std::unique_ptr<StoreCriterion>> criteria_;
public:
    virtual ~StoreCriterionRegistry() = default;
    virtual void registerCriterion(std::string name, std::unique_ptr<StoreCriterion> c);
    virtual std::vector<std::string> getNames() const;
    virtual const StoreCriterion& getCriterion(const std::string& name) const;
};