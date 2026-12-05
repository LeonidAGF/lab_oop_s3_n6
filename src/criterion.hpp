#pragma once

#include "objects.hpp"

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

class CategorySelector final : public GoodsCriterion {
private:
    std::string category;
public:
    CategorySelector(std::string& category) : category(std::move(category)){}
    bool matches(const Goods& g) const override {
        return g.get_category() == category;
    }
};

class ColSelector final : public SupplyCriterion {
    unsigned long long col;
public:
    ColSelector(unsigned long long col_): col(col_){}
    bool matches(const Supply& s) const override {
        return s.col == col;
    }
};

class NameSelector final : public StoreCriterion {
    std::string pattern;
public:
    NameSelector(std::string& pat) : pattern(std::move(pat)) {}
    bool matches(const Store& s) const override {
        return s.get_addres() <= pattern;
    }
};