#pragma once

#include "../Person/person.h"
#include "template.h"
#include "mode.h"
#include "../color.h"

#include <conio.h>
#include <queue>
#include <climits>

class MyGrid
{
private:
  size_t SizeX, SizeY;
  size_t FinishPositionX, FinishPositionY;
  size_t currentMapIndex;
  MyPerson myPerson;
  std::vector<std::string> gridTemplate;
  size_t mode;
  size_t hint;
public:
  MyGrid();
  ~MyGrid();

  size_t getSizeX();
  size_t getSizeY();
  size_t getMode();

  void resetMode();
  void addHint();
  void ShowGrid();
  void UpdatePosition();
  void ShowHint();

  bool hitHint();
  bool checkFinish();
  bool loadNextMap();

  bool isModeFinish();
  bool isModeHint();
  bool isModeGetHint();
  bool isModeDefault();
  bool isModeRejectHint();
  bool isModeShutdown();
  bool isModeWrongInput();
  bool isModeHitObstacle();
};

MyGrid::MyGrid(/* args */)
{
  currentMapIndex = 0;
  gridTemplate = ALL_MAPS[currentMapIndex];
  std::vector<std::pair<int,int>> allowedPosition;

  mode = 0;
  hint = 1;
  SizeY = gridTemplate.size();
  SizeX = gridTemplate[0].size();

  for (int i = 0; i < SizeY; i++){
    for (int j = 0; j < SizeX; j++){
      if (gridTemplate[i][j] == '.') {
        allowedPosition.push_back({i,j});
      } else if (gridTemplate[i][j]=='F'){
        FinishPositionX = j;
        FinishPositionY = i;
      }
    }
  }

  myPerson = MyPerson();
  myPerson.setPosition(allowedPosition);
}

MyGrid::~MyGrid()
{

}

size_t MyGrid::getSizeX(){
  return SizeX;
}

size_t MyGrid::getSizeY(){
  return SizeY;
}

size_t MyGrid::getMode(){
  return mode;
}

void MyGrid::UpdatePosition(){
  std::cout << "Remaining Hint: " << hint << '\n';

  char move;
  std::cout << "Input move: ";
  move = _getch();

  int x = myPerson.getPositionX(), y = myPerson.getPositionY();

  if(move=='W' || move=='w' && y){
      if (gridTemplate[y-1][x] == '#') {
        mode = MODE_HIT_OBSTACLE;
      } else {
        myPerson.decY();
      }
  } else if(move=='A' || move=='a' ) {
      if (gridTemplate[y][x-1] == '#') {
        mode = MODE_HIT_OBSTACLE;
      } else {
        myPerson.decX();
      }
  } else if(move=='S' || move=='s' && 
    (y < SizeY-1)) {
      if (gridTemplate[y+1][x] == '#') {
        mode = MODE_HIT_OBSTACLE;
      } else {
        myPerson.incY();
      }
  } else if(move=='D' || move=='d' && 
    (x < SizeX-1)) {
      if (gridTemplate[y][x+1] == '#') {
        mode = MODE_HIT_OBSTACLE;
      } else {
        myPerson.incX();
      }
  } else if (move=='H' || move=='h') {
    if (hint) {
      hint--;
      mode = MODE_HINT;
    } else {
      mode = MODE_REJECT_HINT;
    }
  } else if (move=='Q' || move=='q') {
    mode = MODE_SHUTDOWN;
  } else {
    mode = MODE_WRONG_INPUT;
  }
}

void MyGrid::ShowGrid(){
  std::string output = "";
  for(int i=0;i < SizeY;i++){
    for(int j=0;j < SizeX;j++){
      if (i==myPerson.getPositionY() && j==myPerson.getPositionX()) {
        output += RED;
        output += "X";
        output += RESET;
      } else if (i==FinishPositionY && j==FinishPositionX) {
        output += BLUE;
        output += "F";
        output += RESET;
      } else {
        if (gridTemplate[i][j] == '*') {
          output += GOLD;
          output += gridTemplate[i][j];
          output += RESET;
        } else if (gridTemplate[i][j] == '.') {
          output += GREEN;
          output += gridTemplate[i][j];
          output += RESET;
        } else if (gridTemplate[i][j] == '#') {
          output += BG_GRAY;
          output += " ";
          output += BG_RESET;
        }
      }
    }
    output += '\n';
  }
  std::cout << output;
}

void MyGrid::ShowHint(){
  // Using BFS
  int dy[4] = {0,0,1,-1};
  int dx[4] = {1,-1,0,0};

  std::vector<std::vector<int>> val(SizeY, std::vector<int>(SizeX, INT_MAX));
  std::vector<std::vector<char>> backChar(SizeY, std::vector<char>(SizeX, '.'));

  std::queue<std::pair<int,int>> q;
  q.push({myPerson.getPositionY(), myPerson.getPositionX()});
  val[myPerson.getPositionY()][myPerson.getPositionX()] = 0;

  while (q.size()) {
    int y = q.front().first, x = q.front().second;
    q.pop();

    if (y == FinishPositionY && x == FinishPositionX) {
      break;
    }
    
    for (int i = 0;i < 4; i++) {
      int yy = y + dy[i], xx = x + dx[i];
      if (yy >= 0 && xx >= 0 && yy < SizeY && xx < SizeX && 
          gridTemplate[yy][xx] != '#' 
          && val[yy][xx] > val[y][x] + 1) {
            val[yy][xx] = val[y][x] + 1;
            switch (i) {
              // from right backtracking -> L
              case 0:
                backChar[yy][xx] = 'L';
                break;
              // from left backtracking -> R
              case 1:
                backChar[yy][xx] = 'R';
                break;
              // from bottom backtracking -> T
              case 2:
                backChar[yy][xx] = 'T';
                break;
              // from top backtracking -> B
              case 3:
                backChar[yy][xx] = 'B';
                break;
              default:
                break;
            }
            q.push({yy, xx});
      }
    }
  }

  // debug only
  // for(int i=0;i<SizeY;i++){
  //   for(int j=0;j<SizeX;j++){
  //     std::cout << backChar[i][j];
  //   }
  //   std::cout << '\n';
  // }

  size_t finishPosY = FinishPositionY, finishPosX = FinishPositionX;
  while (finishPosY != myPerson.getPositionY() || finishPosX != myPerson.getPositionX()) {
      char current = backChar[finishPosY][finishPosX];
      backChar[finishPosY][finishPosX] = 'C';
      bool flag = 0;
      switch (current) {
        case 'L':
          finishPosX--;
          break;
        case 'R':
          finishPosX++;
          break;
        case 'B':
          finishPosY++;
          break;
        case 'T':
          finishPosY--;
          break;
        default:
          flag = 1;
          break;
      }
      if (flag) break;
  }

  // debug only
  // for(int i=0;i<SizeY;i++){
  //   for(int j=0;j<SizeX;j++){
  //     std::cout << backChar[i][j];
  //   }
  //   std::cout << '\n';
  // }

  std::string output = "";
  for(int i=0;i < SizeY;i++){
    for(int j=0;j < SizeX;j++){
      if (i==myPerson.getPositionY() && j==myPerson.getPositionX()) {
        output += RED;
        output += "X";
        output += RESET;
      } else if (i==FinishPositionY && j==FinishPositionX) {
        output += BLUE;
        output += "F";
        output += RESET;
      } else {
        if (backChar[i][j] == 'C') {
          output += BG_BRIGHT_YELLOW;
        }
        if (gridTemplate[i][j] == '*') {
          output += GOLD;
          output += gridTemplate[i][j];
          output += RESET;
        } else if (gridTemplate[i][j] == '.') {
          output += GREEN;
          output += gridTemplate[i][j];
          output += RESET;
        } else if (gridTemplate[i][j] == '#') {
          output += BG_GRAY;
          output += " ";
          output += BG_RESET;
        }
        if (backChar[i][j] == 'C') {
          output += BG_RESET;
        }
      }
    }
    output += '\n';
  }
  std::cout << output;
}

void MyGrid::addHint(){
  hint++;
}

bool MyGrid::hitHint(){
  if (gridTemplate[myPerson.getPositionY()][myPerson.getPositionX()] == '*'){
    mode = MODE_GET_HINT;
    gridTemplate[myPerson.getPositionY()][myPerson.getPositionX()] = '.';
    return 1;
  }
  return 0;
}

bool MyGrid::checkFinish(){
  if (myPerson.getPositionX()==FinishPositionX && myPerson.getPositionY()==FinishPositionY){
    mode = MODE_FINISH;
    return 1;
  }
  return 0;
}

bool MyGrid::loadNextMap(){
  if (currentMapIndex + 1 >= ALL_MAPS.size()) {
    return false;
  }
  currentMapIndex++;
  gridTemplate = ALL_MAPS[currentMapIndex];

  std::vector<std::pair<int,int>> allowedPosition;
  SizeY = gridTemplate.size();
  SizeX = gridTemplate[0].size();

  for (int i = 0; i < SizeY; i++){
    for (int j = 0; j < SizeX; j++){
      if (gridTemplate[i][j] == '.') {
        allowedPosition.push_back({i,j});
      } else if (gridTemplate[i][j]=='F'){
        FinishPositionX = j;
        FinishPositionY = i;
      }
    }
  }

  myPerson.setPosition(allowedPosition);
  hint = 1;
  mode = MODE_DEFAULT;
  return true;
}

void MyGrid::resetMode(){
  this->mode = MODE_DEFAULT;
}

bool MyGrid::isModeFinish() {
  return (mode == MODE_FINISH);
}

bool MyGrid::isModeHint() {
  return (mode == MODE_HINT);
}

bool MyGrid::isModeGetHint() {
  return (mode == MODE_GET_HINT);
}

bool MyGrid::isModeDefault() {
  return (mode == MODE_DEFAULT);
}

bool MyGrid::isModeRejectHint() {
  return (mode == MODE_REJECT_HINT);
}

bool MyGrid::isModeShutdown() {
  return (mode == MODE_SHUTDOWN);
}

bool MyGrid::isModeWrongInput() {
  return (mode == MODE_WRONG_INPUT);
}

bool MyGrid::isModeHitObstacle() {
  return (mode == MODE_HIT_OBSTACLE);
}