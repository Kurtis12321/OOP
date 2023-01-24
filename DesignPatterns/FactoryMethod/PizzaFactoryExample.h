//
// Created by 30036965 on 17/01/2023.
//

#ifndef DESIGNPATTERNS_PIZZAFACTORYEXAMPLE_H
#define DESIGNPATTERNS_PIZZAFACTORYEXAMPLE_H

#include <iostream>

class Pizza
{
public:
    void Prepare();
    void Bake();
    void Box();

    virtual void AddToppings();
};

class PlainCheese : public Pizza {
public:
    void AddToppings() override;
};

class HamAndPineapple : public Pizza {
public:
    void AddToppings() override;
};

class PizzaFactory {
public:
    virtual Pizza* createPizza(std::string PizzaType);
};

class VeggiePizzaFactory : public PizzaFactory {
public:
    Pizza* createPizza(std::string PizzaType) override;
};

#endif //DESIGNPATTERNS_PIZZAFACTORYEXAMPLE_H
