cmake_minimum_required(VERSION 3.20)
project(DesignPatterns)

set(CMAKE_CXX_STANDARD 14)

add_executable(DesignPatterns main.cpp FactoryMethod/PizzaFactoryExample.cpp FactoryMethod/PizzaFactoryExample.h Singleton/ConsoleGame.cpp Singleton/ConsoleGame.h)
