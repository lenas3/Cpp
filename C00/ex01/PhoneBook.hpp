#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include <string>
#include <iostream>
#include <iomanip>
#include "Contact.hpp"

class PhoneBook
{
    public:
        int getNbContacts(void) const;  //bunu public yaptım çünkü dönen değerine mainden erişmem lazim
        int displayAdd(void);
        int displaySearch(void);
        int displayExit(void);

        PhoneBook(void);
        ~PhoneBook(void);

    private:
        Contact _contacts[8];
        int displayContacts(void);
        std::string fixLength(std::string word);
        int _nbContacts;
        int _index;
};

#endif