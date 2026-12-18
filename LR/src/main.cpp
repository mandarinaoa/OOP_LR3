#include "MainMenu.h"
#include <exception>
#include <iostream>

int main(){
    try{
        MainMenu menu;
        menu.run();
    }catch (const std::exception& error){
        std::cout << "Ошибка: " << error.what() << '\n';
    }
}
