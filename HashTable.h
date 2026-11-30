#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "SeparateChaining.h"
#include "CampusGraph.h"
#include <string>
#include <vector>

struct Category{
    std::string name ="blank";
    float count = 0.0;
};

class HashTable
{
    public:

    static const int M = 11; // const prime number for the table size to spread entries better

    //constructor
    HashTable();

    //destructor
    ~HashTable();

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    void loadFacilities(const std::string& path, const CampusGraph& graph);

    //add a facility to the table
    bool loadTable(Facilities& tempFac);

    //hash the key into the index
    int hash(const std::string& id) const;

    //duplicate check
    bool isDuplicate(std::string facID);

    //find by ID, by name, by category
    void findID(std::string facID);
    void findFacName(std::string searchfacName);
    void findCat(std::string searchfacCat);

    void displayAll();

    void FacCatReport();

    private:

        int totalCount;
        int collisions;
        float totalAccepted;
        Chain* table[M];

        std::vector<Category> CatHistory;

};

#endif
