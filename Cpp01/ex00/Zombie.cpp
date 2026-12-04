#include "Zombie.hpp"

Zombie::Zombie()
{}

void Zombie::setName(std::string name)
{
    _name = name;
}
void Zombie::announce()
{
    std::cout << _name << ":  BraiiiiiiinnnzzzZ..." << std::endl;
}

Zombie::~Zombie()
{
    std::cout << _name << " has been dead." << std::endl;
}