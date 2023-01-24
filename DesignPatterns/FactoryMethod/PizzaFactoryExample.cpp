//
// Created by 30036965 on 17/01/2023.
//

#include "PizzaFactoryExample.h"

/************************************************
 *                  Pizza Class
 ***********************************************/

void Pizza::Prepare()
{
    std::cout << "PREP:: Preparing pizza" << std::endl;
    std::cout << "PREP:: Making dough" << std::endl;
    this->AddToppings();
    std::cout << "PREP:: Pizza is prepared" << std::endl;

    this->Bake();
}

void Pizza::Bake()
{
    std::cout << "BAKING:: Baking pizza" << std::endl;
    std::cout << "BAKING:: Pizza is baked" << std::endl;

    this->Box();
}

void Pizza::Box()
{
    std::cout << "BOXING:: Boxing pizza" << std::endl;
    std::cout << "BOXING:: Pizza is boxed" << std::endl;

    std::cout << "Pizza is ready" << std::endl;
}

void Pizza::AddToppings()
{
    std::cout << "TOPPINGS:: Adding Tomato Sauce" << std::endl;
}


/************************************************
 *                  PlainCheese Class
 ***********************************************/

void PlainCheese::AddToppings()
{
    Pizza::AddToppings();
    std::cout << "TOPPINGS:: Adding Cheese" << std::endl;
}


/************************************************
 *                  HamAndPineapple Class
 ***********************************************/

void HamAndPineapple::AddToppings()
{
    Pizza::AddToppings();
    std::cout << "TOPPINGS:: Adding Cheese" << std::endl;
    std::cout << "TOPPINGS:: Adding Ham" << std::endl;
    std::cout << "TOPPINGS:: Adding Pineapple" << std::endl;
}


/************************************************
 *                  PizzaFactory Class
 ***********************************************/

Pizza* PizzaFactory::createPizza(std::string PizzaType)
{
    if (PizzaType == "PlainCheese")
    {
        return new PlainCheese();
    }
    else if (PizzaType == "HamAndPineapple")
    {
        return new HamAndPineapple();
    }
    else
    {
        return nullptr;
    }
}

int main()
{
    std::cout << "Enter pizza type: ";
    std::string pizzaType;
    std::cin >> pizzaType;

    Pizza* pizza = PizzaFactory::createPizza(pizzaType);
    pizza->Prepare();
}