#pragma once
#include <string>
#include <memory>


class Store final{
	std::string addres;
	unsigned long long id;
public:
	Store(std::string& addres_, unsigned long long id_): addres(std::move(addres_)),id(id_){}
	std::string get_addres() const { return addres; }
	unsigned long long get_id() const { return id; }
};

class Goods final{
	unsigned long long id;
	std::string name;
	std::string category;
	unsigned long long stock;
public:
	Goods(unsigned long long id_,std::string& name_,std::string& category_, unsigned long long stock_):id(id_),name(std::move(name_)),category(std::move(category_)),stock(stock_){}
	std::string get_name() const { return name; }
	std::string get_category() const { return category; }
	unsigned long long get_id() const { return id; }
	unsigned long long get_stock() const { return stock; }
};

class Supply {
public:
	unsigned long long id = 0;
	unsigned long long goodId = 0;
	unsigned long long storeId = 0;
	unsigned long long col;
	virtual ~Supply() = default;
	virtual std::string getTypeName() const = 0;
	virtual double calculateCost(double basePrice) const = 0;
	virtual int getDeliveryDays() const = 0;
};

class FastSupply final : public Supply {
public:
	~FastSupply() = default;
	std::string getTypeName() const override {
		return "FAST";
	}
	double calculateCost(double basePrice) const override {
		return col * basePrice * 2;
	}
	int getDeliveryDays() const override {
		return col * ((storeId > 0) + storeId);
	}
};

class RegularSupply final : public Supply {
public:
	~RegularSupply() = default;
	std::string getTypeName() const override {
		return "Regular";
	}
	double calculateCost(double basePrice) const override {
		return col * basePrice;
	}
	int getDeliveryDays() const override {
		return col * ((storeId > 0) + storeId) * 1000;
	}
};

class SupplyFactory {
public:
	virtual ~SupplyFactory() = default;
	virtual std::string getTypeName() const = 0;
	virtual std::unique_ptr<Supply> create(int id, int prodId, int stId, int col) const = 0;
};

class RegularSupplyFactory final : public SupplyFactory {
public:
	std::string getTypeName() const override {
		return "Regular";
	}
	std::unique_ptr<Supply> create(int id, int prodId, int stId, int col) const override {
		auto d = std::make_unique<RegularSupply>();
		d->id = id;
		d->goodId = prodId;
		d->storeId = stId;
		d->col = col;
		return std::move(d);
	}
};

class FastSupplyFactory final: public SupplyFactory {
public:
	std::string getTypeName() const override { 
		return "Fast";
	}
	std::unique_ptr<Supply> create(int id, int prodId, int stId, int col) const override {
		auto d = std::make_unique<FastSupply>();
		d->id = id;
		d->goodId = prodId;
		d->storeId = stId;
		d->col = col;
		return std::move(d);
	}
};
