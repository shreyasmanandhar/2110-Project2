//Samuel Smethers
//Linked list to use in hash table to chain in separate bins
#include "SeparateChaining.h"
#include <iostream>
#include "Utils.h"

using namespace std;

Chain::Chain(){
    front = nullptr;
    rear = nullptr;
    count = 0;
}

Chain::~Chain(){
    RemoveChain();
}

void Chain::RemoveChain()
{
    Node* current = front;
    while (current !=nullptr){
        Node* next = current->next;
        delete current;
        current = next;
    }
    front = nullptr;
    rear = nullptr;
    count = 0;
}

void Chain::printAll() const{
    for (Node* current = front; current != nullptr; current = current->next){
        cout<<current->data.getID()<<'|'<<current->data.getFacName()<<'|'<<current->data.getBuildName()<<'|'<<current->data.getCat()<<endl;
    }
}


void Chain::addFacility(const Facilities& tempFac)
{
    Node* newNode = new Node(tempFac);
    if (rear == nullptr){
        front = newNode;
        rear = newNode;
    }
    else{
        rear->next = newNode;
        rear = newNode;
    }
    count = count+1;
}

bool Chain::isEmpty() const{
    return front == nullptr;
}

Facilities* Chain::searchID(string inputID)
{
    for (Node* current = front; current!= nullptr; current = current->next){
        if (current->data.getID() == inputID){
            return &current->data;
        }
    }
    return nullptr;
}

int Chain::searchName(string inputName, int bucket)
{
    bool found = false;
    int MatchCnt =0;

    for (Node* current = front; current!= nullptr; current = current->next){
        if(equalsIgnoreCase(current->data.getFacName(), inputName)){
            found = true;
            cout<<"Found -> " <<current->data.getID()<<'|'<<current->data.getFacName()<<'|'<<current->data.getBuildName()<<'|'<<current->data.getCat()<<endl;
            ++MatchCnt;
        }
    }

    if(!found)
    {
        cout<< "No facility with Name \""<<inputName<<"\" was found in bucket # " << bucket <<"."<<endl;
    }
     return MatchCnt;
}

int Chain::searchCat(string inputCat, int bucket)
{
    bool found = false;
    int MatchCnt =0;

    for (Node* current = front; current!= nullptr; current = current->next){
        if(equalsIgnoreCase(current->data.getCat(), inputCat)){
            found = true;
            cout<<"Found -> " <<current->data.getID()<<'|'<<current->data.getFacName()<<'|'<<current->data.getBuildName()<<'|'<<current->data.getCat()<<endl;
            ++MatchCnt;
        }
    }

    if(!found)
    {
        cout<< "No facility with category \""<<inputCat<<"\" was found in bucket # " << bucket <<"."<<endl;
    }
     return MatchCnt;
}

bool Chain::isDuplicate(string tempID)
{
    for (Node* current = front; current!= nullptr; current = current->next){
        if (tempID == current->data.getID()){
            return true;
        }
    }
    return false;
}

float Chain::searchMatch(std::string name)
{
    float tempCount = 0.0;
    for (Node* current = front; current!= nullptr; current = current->next){
        if(current->data.getCat() == name)
        {
            tempCount++;
        }
    }

    return tempCount;
}
