#ifndef TYPES_H
#define TYPES_H
#include <string>

struct Cylinder
{
	double radius;
	double height;
};

struct Component
{
	std::string name;
	std::string category;
	double price;
};

struct CmpByVolume
{
	bool operator() (const Cylinder& a, const Cylinder& b) const
	{
		return (a.radius * a.radius * a.height) < (b.radius * b.radius * b.height);
	}
};

struct CmpByBaseArea
{
	bool operator() (const Cylinder& a, const Cylinder& b) const
	{
		return a.radius * a.radius > b.radius * b.radius;
	}
};

#endif 
