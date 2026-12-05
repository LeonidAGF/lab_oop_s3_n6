#include "criterion.hpp"

CategorySelector::CategorySelector(const std::string& category)
    : category(category) {
}

bool CategorySelector::matches(const Goods& g) const {
    return g.get_category() == category;
}

std::string CategorySelector::getName() const {
    return "GoodsCriterion::CategorySelector";
}

ColSelector::ColSelector(unsigned long long col_)
    : col(col_) {
}

bool ColSelector::matches(const Supply& s) const {
    return s.getCol() == col;
}

std::string ColSelector::getName() const {
    return "SupplyCriterion::ColSelector";
}

NameSelector::NameSelector(const std::string& pat)
    : pattern(pat) {
}

bool NameSelector::matches(const Store& s) const {
    return s.get_addres().find(pattern) != std::string::npos;
}

std::string NameSelector::getName() const {
    return "StoreCriterion::NameSelector";
}

void GoodsCriterionRegistry::registerCriterion(std::string name, std::unique_ptr<GoodsCriterion> c) {
    criteria_[std::move(name)] = std::move(c);
}

std::vector<std::string> GoodsCriterionRegistry::getNames() const {
    std::vector<std::string> names;
    for (const auto& [name, _] : criteria_) {
        names.push_back(name);
    }
    return names;
}

const GoodsCriterion& GoodsCriterionRegistry::getCriterion(const std::string& name) const {
    return *criteria_.at(name);
}

void SupplyCriterionRegistry::registerCriterion(std::string name, std::unique_ptr<SupplyCriterion> c) {
    criteria_[std::move(name)] = std::move(c);
}

std::vector<std::string> SupplyCriterionRegistry::getNames() const {
    std::vector<std::string> names;
    for (const auto& [name, _] : criteria_) {
        names.push_back(name);
    }
    return names;
}

const SupplyCriterion& SupplyCriterionRegistry::getCriterion(const std::string& name) const {
    return *criteria_.at(name);
}

void StoreCriterionRegistry::registerCriterion(std::string name, std::unique_ptr<StoreCriterion> c) {
    criteria_[std::move(name)] = std::move(c);
}

std::vector<std::string> StoreCriterionRegistry::getNames() const {
    std::vector<std::string> names;
    for (const auto& [name, _] : criteria_) {
        names.push_back(name);
    }
    return names;
}

const StoreCriterion& StoreCriterionRegistry::getCriterion(const std::string& name) const {
    return *criteria_.at(name);
}