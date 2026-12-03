#pragma once

#include "objects.hpp"

class Criterion {
public:
    virtual ~Criterion() = default;
    virtual bool matches(const Book& book) const = 0;
};

class BookSelector final : public Criterion {
private:
    int l;
    int h;
    int minPagesNum;
public:
    BookSelector(int lo, int hi, int minPages) : l(lo), h(hi), minPagesNum(minPages) {}
    bool matches(const Book& book) const override {
        return book.getYear() >= l && book.getYear() < h && book.getPages() >= minPagesNum;
    }
};

class AllSelector final : public Criterion {
public:
    bool matches(const Book& book) const override {
        return true;
    }
};