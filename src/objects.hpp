#pragma once
#include <string>
#include <memory>
#include <map>
#include <vector>

using ull = unsigned long long;

class Store final{
	std::string addres = "";
	ull id = 0;
public:
	Store() {}
	Store(const std::string& addres_, ull id_);
	std::string get_addres() const;
	ull get_id() const;
	void set_addres(const std::string& s);
	void set_id(ull id_);
};

class Goods final{
	ull id = 0;
	std::string name = "";
	std::string category = "none";
	ull stock = 0;
public:
	Goods(){}
	Goods(ull id_, const std::string& name_, const std::string& category_, ull stock_);
	std::string get_name() const;
	std::string get_category() const;
	ull get_id() const;
	ull get_stock() const;
	void set_name(const std::string& s);
	void set_category(const std::string& s);
	void set_id(ull id_);
	void set_stock(ull stock_);
};

class Supply {
protected:
	ull id = 0;
	ull goodId = 0;
	ull storeId = 0;
	ull col = 0;
public:
	ull getId() const;
	ull getGoodId() const;
	ull getStoreId() const;
	ull getCol() const;
	void setId(ull id_);
	void setGoodId(ull id_);
	void setStoreId(ull id_);
	void setCol(ull col_);
	virtual ~Supply() = default;
	virtual std::string getTypeName() const = 0;
	virtual double calculateCost(double basePrice) const = 0;
	virtual int getDeliveryDays() const = 0;
};

class FastSupply final : public Supply {
public:
	~FastSupply() = default;
	std::string getTypeName() const override;
	double calculateCost(double basePrice) const override;
	int getDeliveryDays() const override;
};

class RegularSupply final : public Supply {
public:
	~RegularSupply() = default;
	std::string getTypeName() const override;
	double calculateCost(double basePrice) const override;
	int getDeliveryDays() const override;
};

class SupplyFactory {
public:
	virtual ~SupplyFactory() = default;
	virtual std::string getTypeName() const = 0;
	virtual std::unique_ptr<Supply> create(ull id, ull prodId, ull stId, ull col) const = 0;
};

class RegularSupplyFactory final : public SupplyFactory {
public:
	std::string getTypeName() const override;
	std::unique_ptr<Supply> create(ull id, ull prodId, ull stId, ull col) const override;
};

class FastSupplyFactory final: public SupplyFactory {
public:
	std::string getTypeName() const override;
	std::unique_ptr<Supply> create(ull id, ull prodId, ull stId, ull col) const override;
};



class SupplyFactoryRegistry final{
	std::map<std::string, std::unique_ptr<SupplyFactory>> factories_;
public:
	void registerFactory(std::string name, std::unique_ptr<SupplyFactory> factory) {
		factories_[std::move(name)] = std::move(factory);
	}

	std::vector<std::string> getTypes() const {
		std::vector<std::string> types;
		for (const auto& el : factories_) {
			types.push_back(el.first);
		}
		return types;
	}

	const SupplyFactory& getFactory(const std::string& name) const {
		return *factories_.at(name);
	}

	std::unique_ptr<Supply> create(
		const std::string& type,ull id, ull goodId, ull storeId, ull col) const {
		return factories_.at(type)->create(id, goodId, storeId, col);
	}
};