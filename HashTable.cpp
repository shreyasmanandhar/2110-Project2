#include "HashTable.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

//constructor
HashTable::HashTable(){
    totalCount = 0;
    collisions = 0;
    for(int i =0; i <M; ++i) //iterate through and assign all initial pointers to null
    {
        table[i] = new Chain();
    }
}

//destructor
HashTable::~HashTable(){
    for(int i =0; i <M; ++i) //iterate through the pointers in the array and delete the chain at each location
    {
        delete table[i];
        table[i] = nullptr;
    }
}

void HashTable::loadFacilities(const std::string& path, const CampusGraph& graph){
    ifstream in(path.c_str());
    if (!in){
        printOpenError(path);
        printLoadSummary(path, 0, 0);
        return;
    }

    string line;
    int lineNum = 0, accepted = 0, rejected = 0;
    while (getline(in, line)){
        ++lineNum;
        if (isSkippable(line)) continue;

        vector<string> f = splitFields(line);
        if (f.size() != 4){
            printWarning(path, lineNum, "expected 4 fields, found " + to_string(f.size()));
            ++rejected;
            continue;
        }
        if (f[0].empty() || f[1].empty() || f[2].empty() || f[3].empty()){
            printWarning(path, lineNum, "empty field");
            ++rejected;
            continue;
        }

        int b = graph.findBuilding(f[2]);
        if (b == -1){
            printWarning(path, lineNum, "unknown building \"" + f[2] + "\"");
            ++rejected;
            continue;
        }

        Facilities fac;
        fac.setID(toUpper(f[0]));
        fac.setFacName(f[1]);
        fac.setBuildName(graph.getName(b));
        fac.setCat(f[3]);

        if (loadTable(fac)) ++accepted;
        else ++rejected;
    }
    printLoadSummary(path, accepted, rejected,
                     " (capacity " + to_string(M) + ", entries " + to_string(totalCount) +
                     ", collisions " + to_string(collisions) + ")");

    totalAccepted = accepted;
}

//add a facility to the table
bool HashTable::loadTable(Facilities& tempFac){
    string tempID = tempFac.getID();
    int index = hash(tempID);

    bool categoryFound = false;

    if(table[index]->isDuplicate(tempID))
    {
        cout<< "Not accepted, duplicate ID -> "<<tempFac.getID()<<'|'<<tempFac.getFacName()<<'|'<<tempFac.getBuildName()<<'|'<<tempFac.getCat()<<endl;
        return false;
    }

    if(!table[index]->isEmpty())
    {
        collisions++;
    }
    table[index]->addFacility(tempFac);
    tempFac.displayFac();
    
    
    if(CatHistory.size()==0)
    {
        Category tempCat;
        tempCat.name = tempFac.getCat();
        CatHistory.push_back(tempCat);
    }
    else
    {
        Category tempCat;
        tempCat.name = tempFac.getCat();

        vector<Category>::const_iterator it;
        for(it = CatHistory.begin(); it != CatHistory.end(); ++it)
        {
            if(tempFac.getCat() == it->name)
            {
                categoryFound = true;
            }
        }

        if(!categoryFound)
        {
            CatHistory.push_back(tempCat);
        }
    }

    totalCount++;
    return true;
}

//hash the key into the index
int HashTable::hash(const string& id) const{
    unsigned long h = 0;
    for (size_t i = 0; i < id.size(); ++i)
    {
        h = h * 31 + static_cast<unsigned char>(id[i]);
    }
    return static_cast<int>(h % M);
}

bool HashTable::isDuplicate(string facID){
    string id = toUpper(trim(facID));
    return table[hash(id)]->isDuplicate(id);
}

//find id
void HashTable::findID(string facID){
    string id = toUpper(trim(facID));
    Facilities* found = table[hash(id)]->searchID(id);

    if(found == nullptr)
    {
        cout<< "Valid ID "<< facID <<" not found in table.\n";
    }
    else
    {
        cout<< "Found -> " <<found->getID()<<'|'<<found->getFacName()<<'|'<<found->getBuildName()<<'|'<<found->getCat()<<endl;
    }
}

//find facility name
void HashTable::findFacName(string searchfacName){
    string name = trim(searchfacName);
    int bucket = 1;
    int match = 0;

    cout<<endl;
    cout<<"---------------------------------------------------"<<endl;

    for(int i = 0; i < M; ++i)
    {
        match = match + table[i]->searchName(name, bucket);
        ++bucket;
    }

    cout<<"----------------------------------------------"<<endl;
    cout<<endl;
    cout<< "Found #"<<match<<" matching facilities with the name: "<< name <<endl;

}

//find category
void HashTable::findCat(string searchfacCat){
    string category = trim(searchfacCat);
    int bucket = 1;
    int match = 0;

    cout<<endl;
    cout<<"----------------------------------------------"<<endl;

    for(int i = 0; i < M; ++i)
    {
        match = match + table[i]->searchCat(category, bucket);
        ++bucket;
    }

    cout<<"----------------------------------------------"<<endl;
    cout<<endl;
    cout<< "Found #"<<match<<" matching facilities with the category: "<< category <<endl;

}

void HashTable::displayAll(){
    if (totalCount == 0)
    {
        cout << "No facilities are loaded.\n";
        return;
    }
    for (int i = 0; i < M; ++i)
    {
        table[i]->printAll();
    }
}

void HashTable::FacCatReport(){
    cout<<endl;

   if(CatHistory.size() == 0 )
   {
        cout<< "No Categories for facilities." <<endl;
   }
   else
   {
        cout<<setw(30)<< left << "Category" << "| " << setw(16) << left << "Facility Count" << " | " << "Percentage of Accepted" << endl;
        cout << setw(67) <<setfill('-')<<"-"<<endl;
        cout<< setfill(' ');
        vector<Category>::iterator it;
        for(it = CatHistory.begin(); it != CatHistory.end(); ++it)
        {
            for(int i = 0; i < M; ++i)
            {
                it->count = it->count + table[i]->searchMatch(it->name);
        
            }
            
            cout<<setw(30)<< left << it->name << "| " << setw(16) << right << it->count << " | " << setw(22) << right << fixed << setprecision(1) << ((it->count / totalAccepted ) *100.0) << endl;
            cout.unsetf(ios::fixed);
        }
    }

}