//Samuel Smethers
//Linked list to use in hash table to chain in separate bins
#ifndef SEPARATECHAINING_H
#define SEPARATECHAINING_H

#include "Facilities.h"

struct Node{
    Facilities data;
    Node* next;
    Node(const Facilities& tempFac)
    {
        data = tempFac;
        next = nullptr;
    }
};

class Chain{

    public:

    //constructor
    Chain();

    ~Chain();

    Chain(const Chain&) = delete;
    Chain& operator=(const Chain&) = delete;

    //destructor
    void RemoveChain();

    //add facility to end list
    void addFacility(const Facilities& tempFac);

    //check if chain is empty
    bool isEmpty() const;

    //search for ID in chain, search for name, search for category
    Facilities* searchID(std::string inputID);
    int searchName(std::string inputName, int bucket);
    int searchCat(std::string inputCat, int bucket);

    //check for duplicate
    bool isDuplicate(std::string tempID);

    void printAll() const;
    float searchMatch(std::string name);

    private:

        Node* front;
        Node* rear;
        int count;
};

#endif
