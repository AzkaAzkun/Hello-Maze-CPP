#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>

#include "Grid/grid.h"
#include "Grid/mode.h"

std::string logo = R"(
  _    _          _      _      ____    __  __          ____________ 
 | |  | |   /\   | |    | |    / __ \  |  \/  |  /\    |___  /  ____|
 | |__| |  /  \  | |    | |   | |  | | | \  / | /  \      / /| |__   
 |  __  | / /\ \ | |    | |   | |  | | | |\/| |/ /\ \    / / |  __|  
 | |  | |/ ____ \| |____| |___| |__| | | |  | / ____ \  / /__| |____ 
 |_|  |_/_/    \_\______|______\____/  |_|  |/_/    \_\/_____|______|
    )";

void showOpening() {

  std::cout << GOLD << logo << RESET << std::endl;

	std::cout << "Input Move:\n";
  std::cout << "W/w\t: Go to Top\n";
  std::cout << "A/a\t: Go to Left\n";
  std::cout << "S/s\t: Go to Bottom\n";
  std::cout << "D/d\t: Go to Right\n";
  std::cout << "H/h\t: Show Hint to Finish\n";
	std::cout << "Q/q\t: Interrupt Program\n\n";

	std::cout << "Go to " << BLUE << 'F' << RESET << " to finish the Maze!!\n";
	std::cout << "If you get '" << GOLD << '*' << RESET << "' path in the maze, your hint will be added\n\n";
}

int main(int argc, char** argv) {
	std::srand(time(0));
	MyGrid maze = MyGrid();

	// Tutorial
	system("cls");
	showOpening();
	system("pause");

	while(1){
		system("cls");
		std::cout << GOLD << logo << RESET << std::endl;
		if (maze.isModeHint()) {
			maze.ShowHint();
		} else {
			maze.ShowGrid();
		}

		if(maze.checkFinish()){
			if (maze.loadNextMap()) {
				std::cout << GREEN << "Level complete! Loading next map...\n" << RESET;
				system("pause");
			} else {
				std::cout << GREEN << "You completed all maps! Congratulations!\n" << RESET;
				return 0;
			}
		} else if (maze.isModeShutdown()) {
			std::cout << "byeee!!! :(\n";
			return 0;
		}	else {
			if (maze.isModeDefault()){
				maze.UpdatePosition();
				if (maze.isModeRejectHint()) {
					std::cout << RED << "You don't have any Hint yet!\n" << RESET;
					system("pause");
					maze.resetMode();
				} 
				if (maze.hitHint()){
					maze.addHint();
				}
			} else {
				if (maze.isModeGetHint()) {
					std::cout << GOLD <<"You get one hint!!\n" << RESET;
				}	else if (maze.isModeHitObstacle()) {
					std::cout << RED << "AWWW YOU HIT SOMETHING!!! -_-(\n" << RESET;
				} else if (maze.isModeWrongInput()) {
					std::cout << RED << "WRONG INPUT!!! -_-(\n" << RESET;
				} 
				system("pause");
				maze.resetMode();
			}
		}

		
	}
	return 0;
}
