#include "Zombie.hpp"

void Zombie::setName(std::string name)
{
    _name = name;
}

int main()
{
    Zombie *zombie;
    zombie = newZombie("Alice");
    zombie->announce();
    delete zombie;
    return 0;
}