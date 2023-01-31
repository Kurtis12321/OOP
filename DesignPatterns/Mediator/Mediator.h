//
// Created by Kurtis Baker on 31/01/2023.
//

#ifndef DESIGNPATTERNS_MEDIATOR_H
#define DESIGNPATTERNS_MEDIATOR_H


#include <iostream>
#include <string>
#include <vector>
#include <map>

class Mediator;

// Product interface
class Product {
public:
    virtual std::string GetName() = 0;
    virtual float GetPrice() = 0;
};

// Concrete Product classes
class Book : public Product {
public:
    Book(std::string name, float price) : name_(name), price_(price) {}
    std::string GetName() override { return name_; }
    float GetPrice() override { return price_; }

private:
    std::string name_;
    float price_;
};

class Electronics : public Product {
public:
    Electronics(std::string name, float price) : name_(name), price_(price) {}
    std::string GetName() override { return name_; }
    float GetPrice() override { return price_; }

private:
    std::string name_;
    float price_;
};

// Factory class
class ProductFactory {
public:
    static Product* CreateProduct(std::string type, std::string name, float price) {
        if (type == "book") {
            return new Book(name, price);
        }
        else if (type == "electronics") {
            return new Electronics(name, price);
        }
        return nullptr;
    }
};

// Mediator interface
class Mediator {
public:
    virtual void AddProduct(Product* product) = 0;
    virtual void SellProduct(std::string product_name) = 0;
};

// Concrete Mediator class
class Amazon : public Mediator {
public:
    void AddProduct(Product* product) override {
        products_[product->GetName()] = product;
    }

    void SellProduct(std::string product_name) override {
        auto it = products_.find(product_name);
        if (it != products_.end()) {
            std::cout << "Selling product: " << it->second->GetName()
                      << " with price: $" << it->second->GetPrice() << std::endl;
        }
        else {
            std::cout << "Product not found." << std::endl;
        }
    }

private:
    std::map<std::string, Product*> products_;
};

// Singleton class
class AmazonSingleton {
public:
    static Amazon* GetInstance() {
        static Amazon instance;
        return &instance;
    }

private:
    AmazonSingleton() = default;
};

int main() {
    // Create and add products to the online store
    Product* book = ProductFactory::CreateProduct("book", "The Great Gatsby", 9.99);
    AmazonSingleton::GetInstance()->AddProduct(book);

    Product* electronics = ProductFactory::CreateProduct("electronics", "iPhone", 799.99);
    AmazonSingleton::GetInstance()->AddProduct(electronics);

    // Sell a product
    AmazonSingleton::GetInstance()->SellProduct("The Great Gatsby");

    return 0;
}


#endif //DESIGNPATTERNS_MEDIATOR_H