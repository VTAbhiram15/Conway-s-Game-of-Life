#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

void updateNextGrid(const std::vector<std::vector<int>>& grid, std::vector<std::vector<int>>& nextGrid, int rows, int cols){
    for(int r=1; r<rows-1; r++){
        for(int c=1; c<cols-1; c++){
            int neighbours = grid[r - 1][c - 1] + grid[r - 1][c] + grid[r - 1][c + 1] +
                            grid[r    ][c - 1]                  + grid[r    ][c + 1] +
                            grid[r + 1][c - 1] + grid[r + 1][c] + grid[r + 1][c + 1];
            
            if(grid[r][c] == 1){
                nextGrid[r][c] = (neighbours==2 || neighbours==3)? 1: 0;
            }
            else{
                nextGrid[r][c] = (neighbours==3)? 1: 0;
            }
        }
    }
}

int main() {
    srand(time(0));

    sf::ContextSettings settings;
    settings.majorVersion = 3;
    settings.minorVersion = 1;

    sf::RenderWindow window(sf::VideoMode(800, 600), "Conway's Game of Life - Grid Setup", sf::Style::Default, settings);
    window.setFramerateLimit(30);


    int alivePerc = 30;
    const int CELL_SIZE = 5;
    const int COLS = 800/CELL_SIZE;
    const int ROWS = 600/CELL_SIZE;
    bool isPlaying = false;

    // Create a 2D Vector (Rows x Columns) initialized to 0 (Dead)
    std::vector<std::vector<int>> grid(ROWS, std::vector<int>(COLS, 0));
    std::vector<std::vector<int>> nextGrid(ROWS, std::vector<int>(COLS, 0));
   
    for(int i=1; i<ROWS-1; i++){
        for(int j=1; j<COLS-1; j++){
            grid[i][j] = (rand()%100 < alivePerc)? 1: 0;
        }
    }

    // Create our single "Stamp" shape
    sf::RectangleShape cellShape(sf::Vector2f(CELL_SIZE - 1.0f, CELL_SIZE - 1.0f)); // -1.0f leaves a tiny black border between cells
    cellShape.setFillColor(sf::Color::White);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed){
                window.close();
            }

            if(event.type == sf::Event::KeyPressed){
                bool shouldGenerate = false;

                if(event.key.code == sf::Keyboard::Space){
                    isPlaying = !isPlaying;
                    std::cout << (isPlaying? "RUNNING SIM": "PAUSED") << std::endl;
                }

                if(event.key.code == sf::Keyboard::J){
                    alivePerc += 5;
                    if(alivePerc >100) alivePerc = 100;
                    shouldGenerate = true;
                }
                else if(event.key.code == sf::Keyboard::K){
                    alivePerc -= 5;
                    if(alivePerc <=0) alivePerc = 0;
                    shouldGenerate = true;
                }
                else if(event.key.code == sf::Keyboard::R){
                    shouldGenerate = true;
                }

                if (!isPlaying && shouldGenerate) {
                    std::cout << "Regenerating! New Spawn Density: " << alivePerc << "%" << std::endl;

                    for (int i = 1; i < ROWS-1; i++) {
                        for (int j = 1; j < COLS-1; j++) {
                            grid[i][j] = (rand() % 100 < alivePerc) ? 1 : 0;
                        }
                    }
                }

            }

        }

        if(isPlaying){
            updateNextGrid(grid, nextGrid, ROWS, COLS);
            std::swap(grid, nextGrid);
        }


        window.clear(sf::Color::Black); // Clean bg

        // Scan through the entire 2D array
        for (int r = 0; r < ROWS; ++r) {
            for (int c = 0; c < COLS; ++c) {
                // If the cell is alive (1), draw it!
                if (grid[r][c] == 1) {
                    // Calculate pixel position
                    cellShape.setPosition(c * CELL_SIZE, r * CELL_SIZE);
                    window.draw(cellShape);
                }
            }
        }

        window.display();
    }

    return 0;
}