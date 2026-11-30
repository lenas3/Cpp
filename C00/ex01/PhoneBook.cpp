#include "PhoneBook.hpp"

/*
 FIX:
 - isWhitespace alanları saedece harf ve tek boşlukla sınırlandırıyor ama
aslında alanların yalnızca boş olmaması yeterli.
 - displaySearch boş indeksi -48 olarak kabul edip dizi sınırları dışına
çıkıyor. Tekrar girişte biçim doğrulaması yapılmıyor ve çok basamaklı
girdide yalnızca ilk basamak kullanılıyor.
 */
PhoneBook::PhoneBook()
{
    _nbContacts = 0;
    _index = 0;
}

int isValidInput(std::string str)
{
    int i = 0;
    while(str[i])
    {
        if(!isdigit(str[i]) || str[i] == ' ' || str[i] == '\t' || str[i] == '\n')
            return 1;
        i++;
    }
    return 0;
}

int isWhitespace(std::string str)
{
    int i = 0;
    if(isspace(str[i]))
        return 1;
    while(str[i])
    {
        if(!isalpha(str[i]) && str[i] != ' ')
            return 1;
        if(str[i] == ' ' && str[i+1] == ' ')
            return 1;
        i++;
    }
    return 0;
}

int PhoneBook::getNbContacts(void) const
{
    return _nbContacts;
}

int PhoneBook::displayAdd(void)
{
    std::string name;
    std::string lastName;
    std::string nick;
    std::string phoneNum;
    std::string secret;
    
    std::cout << "You're about to add a new contact to the phonebook." << std::endl;
    while(name.empty() || isWhitespace(name) || name == "\t" || name == "\n") {
        std::cout << "Please enter your name: " << std::endl;
        getline(std::cin, name, '\n'); 
        if(std::cin.eof()) return 1;
    }
    while(lastName.empty() || isWhitespace(lastName) || lastName == "\t" || lastName == "\n" ) {
        std::cout << "Please enter your last name: " << std::endl;
        getline(std::cin, lastName, '\n'); 
        if(std::cin.eof()) return 1;
    }
    while(nick.empty()  || isWhitespace(nick) || nick == "\t" || nick == "\n") {
        std::cout << "Please enter your nickname: " << std::endl;
        getline(std::cin, nick, '\n'); 
        if(std::cin.eof()) return 1;
    }
    while(phoneNum.empty() || isdigit(phoneNum[0]) == 0 || phoneNum == "\t" || phoneNum == "\n" ) {
        std::cout << "Please enter your phone number: " << std::endl;
        getline(std::cin, phoneNum, '\n');
        if(std::cin.eof()) return 1;
    }
    while(secret.empty() || isWhitespace(secret) || secret == "\t" || secret == "\n" ) {
        std::cout << "Give us your darkest secret: " << std::endl;
        getline(std::cin, secret, '\n');
        if(std::cin.eof()) return 1;
    }   
    _contacts[_index].setName(name);
    _contacts[_index].setLastName(lastName);
    _contacts[_index].setNickname(nick);
    _contacts[_index].setPhoneNum(phoneNum);
    _contacts[_index].setDarkestSecret(secret);
    if(_index == 7) _index = 0; 
    else    _index++;
    if(_nbContacts < 8) _nbContacts++;
    std::cout << "Contact Added! Returning to selection menu..." << std::endl;
    std::cout << "---------------------------------------------" << std::endl;
    return 0;
}

std::string PhoneBook::fixLength(std::string word)
{
    int i = 0;
    std::string dup;
    while(word[i] && i < 9)
    {
        dup += word[i];
        i++;
    }
    dup += '.';
    return (dup);
}

int PhoneBook::displayContacts(void)
{
    int i = 0;
    std::string name;
    std::string lastName;
    std::string nick;
    if(_nbContacts == 0)
    {
        std::cout << "No contacts saved yet!" << std::endl;
        return 1;
    }
    std::cout << "--- Saved Contacts ---" << std::endl;
    while (i < _nbContacts && _nbContacts > 0 )
    {
        name = _contacts[i].getName();
        lastName = _contacts[i].getLastName();
        nick = _contacts[i].getNickName();
        if(name.length() >= 10)
            name = fixLength(name);
        if(lastName.length() >= 10)
            lastName = fixLength(lastName);
        if(nick.length() >= 10)
            nick = fixLength(nick);
        std::cout << std::setw(10) << i << "|" << std::setw(10) << name << "|" << std::setw(10) << lastName << "|" << std::setw(10) << nick << std::endl;
        i++;
    }
    return 0;
}

int PhoneBook::displaySearch(void)
{
    std::string input;
    int index = 0;
    while(displayContacts() == 1)
        return 0;
    std::cout << "Enter an index: " << std::endl;
    getline(std::cin, input, '\n');
    if(std::cin.eof())  return 1;
    while(isValidInput(input) == 1)
    {
        std::cout << "Invalid index!" << std::endl << "Enter an index: " << std::endl;
        getline(std::cin, input, '\n');
        index = input[0] - '0';
        if(std::cin.eof())  return 1;
    }
    index = input[0] - '0';
    while(index > _nbContacts || index >= _nbContacts)
    {
        std::cout << "Invalid index!" << std::endl << "Enter an index: " << std::endl;
        getline(std::cin, input, '\n');
        index = input[0] - '0';
        if(std::cin.eof())  return 1;
    }
    if(std::cin.eof())  
        return 1;
    std::cout << "Index: " << index << std::endl;
    std::cout << "Name: " << _contacts[index].getName() << std::endl; 
    std::cout << "Last Name: " << _contacts[index].getLastName() << std::endl;
    std::cout << "Nickname: " << _contacts[index].getNickName() << std::endl;
    std::cout << "Phone Number: "<< _contacts[index].getPhoneNum() << std::endl;
    std::cout << "Darkest Secret: " << _contacts[index].getDarkestSecret() << std::endl;
    return 0;
}

int main()
{
    std::string input;
    PhoneBook ptr;
    while(1)
    {
        std::cout << "Welcome! Select one of these: ADD, SEARCH or EXIT?" << std::endl;
        getline(std::cin, input, '\n');
        if (std::cin.eof())  break;
        if(input == "ADD")
        {
            if(ptr.displayAdd() == 1)  return 0;
        }
        else if(input == "SEARCH")
        {
            if(ptr.displaySearch() == 1)  return 0;
        }
        else if(input == "EXIT")
            return 0;
        else
            std::cout << "Invalid input! Please enter a valid command." << std::endl;
    }
    return 0;
}

PhoneBook::~PhoneBook()
{
    std::cout << "exiting..." << std::endl;
}
