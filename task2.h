#ifndef TASK2_H
#define TASK2_H
#include "types.h"
#include "utils.h"
#include <map>

class Task2
{
private:
	std::map<int, Component> components;
public:
	void input();
	void load(const std::string& filename);
	void append(int key, const Component& a);
	void erase(int key);
	void find(int key);
	void print();
	void saveToFile(const std::string& filename);
	void menu();
	void clear() { components.clear(); }
};

#endif
