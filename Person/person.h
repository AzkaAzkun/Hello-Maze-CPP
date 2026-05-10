#pragma once

#include <iostream>
#include <cstdlib>
#include <vector>

class MyPerson
{
private:
  size_t PositionX, PositionY;
public:
  MyPerson();
  ~MyPerson();

  size_t getPositionX();
  size_t getPositionY();

  void setPosition(std::vector<std::pair<int,int>> allowedPosition);
  void incX();
  void incY();
  void decX();
  void decY();
};

MyPerson::MyPerson() {}

size_t MyPerson::getPositionX(){
  return PositionX;
}

size_t MyPerson::getPositionY(){
  return PositionY;
}

void MyPerson::setPosition(std::vector<std::pair<int,int>> allowedPosition)
{
  std::pair<int,int> chosenPosition = allowedPosition[std::rand() % allowedPosition.size()];
  PositionX = chosenPosition.second;
  PositionY = chosenPosition.first;
}

void MyPerson::incX(){
  PositionX++;
}

void MyPerson::incY(){
  PositionY++;
}

void MyPerson::decX(){
  PositionX--;
}

void MyPerson::decY(){
  PositionY--;
}

MyPerson::~MyPerson()
{
}