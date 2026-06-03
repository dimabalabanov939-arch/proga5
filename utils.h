#ifndef UTILS_H
#define UTILS_H
#include <iostream>
#include <fstream>
#include "types.h"

void printMenu();

Cylinder inputCylinderFromConsole();
Cylinder inputCylinderFromFile(std::ifstream& file);

Component inputComponentFromConsole();
Component inputComponentFromFile(std::ifstream& file);

void outputCylinderToConsole(const Cylinder& a);
void outputCylinderToFile(const Cylinder& a, const std::string& Filename);

void outputComponentToConsole(const Component& a);
void outputComponentToFile(const Component& a, const std::string& Filename);

double getVolume(const Cylinder& a);
double getArea(const Cylinder& a);

int safeInputInt();
double safeInputDouble();


#endif