#ifndef TASK1_H
#define TASK1_H
#include <iostream>
#include <set>
#include "types.h"
#include "utils.h"



template<typename Comparator>
class Task1
{
private:
    std::multiset<Cylinder, Comparator> ms;
public:
    void load(const std::string& filename); 
    void input();                           
    void add(const Cylinder& a);                             
    void removeGreater(const Cylinder& c);                   
    void findGreater(const Cylinder& c);
    void printToConsole();                  
    void printToFile(const std::string& filename); 
    void menu();       
    void clear() { ms.clear(); }
};

#endif // !TASK1_H

