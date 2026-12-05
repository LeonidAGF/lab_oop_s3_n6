#include "objects.hpp"

Store::Store() {}
Store::Store(const std::string& addres_, unsigned long long id_) : addres(addres_), id(id_) {}
std::string Store::get_addres() const { 
	return addres;
}
unsigned long long Store::get_id() const {
	return id;
}
void Store::set_addres(const std::string& s) { 
	addres = s;
}
void Store::set_id(unsigned long long id_) { 
	id = id_; 
}

Goods::Goods() {}
Goods::Goods(unsigned long long id_, const std::string& name_, const std::string& category_, unsigned long long stock_) :id(id_), name(name_), category(category_), stock(stock_) {}
std::string Goods::get_name() const { 
	return name;
}
std::string Goods::get_category() const { 
	return category;
}
unsigned long long Goods::get_id() const { 
	return id;
}
unsigned long long Goods::get_stock() const { 
	return stock;
}
void Goods::set_name(const std::string& s) { 
	name = s;
}
void Goods::set_category(const std::string& s) { 
	category = s;
}
void Goods::set_id(unsigned long long id_) {
	id = id_;
}
void Goods::set_stock(unsigned long long stock_) { 
	stock = stock_;
}

unsigned long long Supply::getId() const { 
	return id;
}
unsigned long long Supply::getGoodId() const { 
	return goodId;
}
unsigned long long Supply::getStoreId() const { 
	return storeId;
}
unsigned long long Supply::getCol() const {
	return col;
}
void Supply::setId(unsigned long long id_) {
	id = id_;
}
void Supply::setGoodId(unsigned long long id_) { 
	goodId = id_;
}
void Supply::setStoreId(unsigned long long id_) { 
	storeId = id_;
}
void Supply::setCol(unsigned long long col_) { 
	col = col_;
}

std::string FastSupply::getTypeName() const {
	return "Fast";
}
double FastSupply::calculateCost(double basePrice) const {
	return col * basePrice * 2;
}
int FastSupply::getDeliveryDays() const {
	return col * ((storeId > 0) + storeId);
}

std::string RegularSupply::getTypeName() const {
	return "Regular";
}
double RegularSupply::calculateCost(double basePrice) const {
	return col * basePrice;
}
int RegularSupply::getDeliveryDays() const {
	return col * ((storeId > 0) + storeId) * 1000;
}

std::string RegularSupplyFactory::getTypeName() const {
	return "Regular";
}
std::unique_ptr<Supply> RegularSupplyFactory::create(unsigned long long id, unsigned long long prodId, unsigned long long stId, unsigned long long col) const {
	auto d = std::make_unique<RegularSupply>();
	d->setId(id);
	d->setGoodId(prodId);
	d->setStoreId(stId);
	d->setCol(col);
	return d;
}

std::string FastSupplyFactory::getTypeName() const {
	return "Fast";
}
std::unique_ptr<Supply> FastSupplyFactory::create(unsigned long long id, unsigned long long prodId, unsigned long long stId, unsigned long long col) const {
	auto d = std::make_unique<FastSupply>();
	d->setId(id);
	d->setGoodId(prodId);
	d->setStoreId(stId);
	d->setCol(col);
	return d;
}