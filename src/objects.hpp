#pragma once
#include <string>
#include <memory>

class Store final{
	std::string addres = "";
	unsigned long long id = 0;
public:
	Store() {}
	Store(const std::string& addres_, unsigned long long id_);
	std::string get_addres() const;
	unsigned long long get_id() const;
	void set_addres(const std::string& s);
	void set_id(unsigned long long id_);
};

class Goods final{
	unsigned long long id = 0;
	std::string name = "";
	std::string category = "none";
	unsigned long long stock = 0;
public:
	Goods(){}
	Goods(unsigned long long id_, const std::string& name_, const std::string& category_, unsigned long long stock_);
	std::string get_name() const;
	std::string get_category() const;
	unsigned long long get_id() const;
	unsigned long long get_stock() const;
	void set_name(const std::string& s);
	void set_category(const std::string& s);
	void set_id(unsigned long long id_);
	void set_stock(unsigned long long stock_);
};

class Supply {
protected:
	unsigned long long id = 0;
	unsigned long long goodId = 0;
	unsigned long long storeId = 0;
	unsigned long long col = 0;
public:
	unsigned long long getId() const;
	unsigned long long getGoodId() const;
	unsigned long long getStoreId() const;
	unsigned long long getCol() const;
	void setId(unsigned long long id_);
	void setGoodId(unsigned long long id_);
	void setStoreId(unsigned long long id_);
	void setCol(unsigned long long col_);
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
	virtual std::unique_ptr<Supply> create(unsigned long long id, unsigned long long prodId, unsigned long long stId, unsigned long long col) const = 0;
};

class RegularSupplyFactory final : public SupplyFactory {
public:
	std::string getTypeName() const override;
	std::unique_ptr<Supply> create(unsigned long long id, unsigned long long prodId, unsigned long long stId, unsigned long long col) const override;
};

class FastSupplyFactory final: public SupplyFactory {
public:
	std::string getTypeName() const override;
	std::unique_ptr<Supply> create(unsigned long long id, unsigned long long prodId, unsigned long long stId, unsigned long long col) const override;
};
