#include <SFML/Graphics.hpp>
#include <sstream> 
#include <iostream>
using namespace std;

const int ROWS=6;
const int COLS=7;
const float TOKEN_RADIUS=35.f;
const float CELL_SIZE=90.f;
const sf::Color P1_COLOR=sf::Color::Red;
const sf::Color P2_COLOR=sf::Color::Yellow;

enum GameState {Menu,Play,Gameover};

int GameBoard[ROWS][COLS] ={0};
int CurrentPlayer=1; //1=player1 , 2=player2
GameState gameState=Menu; 

bool DropToken(int col) {
    for (int row = ROWS-1; row>=0; --row) {
        if (GameBoard[row][col]==0) {
            GameBoard[row][col]=CurrentPlayer;
            return true;
        }
    }
    return false;
}

bool CheckWin(int player) {
	int row,col;
    //Horizontal
    for(row=0; row<ROWS; ++row) {
        for (col=0; col<=COLS-4; ++col) {
            if (GameBoard[row][col]==player && GameBoard[row][col+1]==player && GameBoard[row][col+2]==player && GameBoard[row][col+3]==player) 
			{
                return true;
            }
        }
    }
    
    for(col=0; col<COLS; ++col)//vertical
	{
        for (row=0; row<=ROWS-4; ++row) {
            if (GameBoard[row][col]==player && GameBoard[row+1][col]==player && GameBoard[row+2][col]==player && GameBoard[row+3][col]==player)
			 {
                return true; }
        } }
    
    for (row=0; row<=ROWS-4; ++row)//diagonal1
	 {
        for (col=0; col<=COLS-4; ++col) {
            if (GameBoard[row][col]==player && GameBoard[row+1][col+1]==player && GameBoard[row+2][col+2]==player && GameBoard[row+3][col+3]==player) {
                return true;
            }
        }
    }

    for (row=0; row<=ROWS-4; ++row)//diagonal2
	 {
        for (col=3; col<COLS; ++col) {
            if (GameBoard[row][col]==player && GameBoard[row+1][col-1]==player && GameBoard[row+2][col-2]==player && GameBoard[row+3][col-3]==player) 
			{
                return true;
            } }
    }
    return false;
}


void DrawBoard(sf::RenderWindow& window) {
	int row,col;
    sf::CircleShape token(TOKEN_RADIUS);
    token.setOutlineThickness(5.f);
    token.setOutlineColor(sf::Color::Black);

    for (row=0;row<ROWS;++row) {
        for (col = 0; col < COLS; ++col) {
            token.setFillColor(sf::Color::White);
            token.setPosition(col * CELL_SIZE, (row + 1) * CELL_SIZE);
            window.draw(token);

            if (GameBoard[row][col] == 1) {
                token.setFillColor(P1_COLOR);
                token.setPosition(col * CELL_SIZE, (row + 1) * CELL_SIZE);
                window.draw(token);
            } else if (GameBoard[row][col]==2) {
                token.setFillColor(P2_COLOR);
                token.setPosition(col * CELL_SIZE, (row + 1) * CELL_SIZE);
                window.draw(token);
            }
        }
    }
}

int main() {
	//forming window
    sf::RenderWindow window(sf::VideoMode(COLS * CELL_SIZE, (ROWS + 1) * CELL_SIZE), "Connect 4");
    sf::CircleShape cursorToken(TOKEN_RADIUS);
    cursorToken.setOutlineThickness(5.f);
    cursorToken.setOutlineColor(sf::Color::Black);

    // loading image
    sf::Texture menuTexture;
    if (!menuTexture.loadFromFile("welcome.png")) {
        std::cout << "Failed to load menu texture!" << std::endl;
        return 1;
    }
    sf::Sprite menuSprite(menuTexture);
    
    //loading font
    sf::Font font;
    if (!font.loadFromFile("Arial.ttf")) {
        std::cout << "Failed to load font!" << std::endl;
        return 1;
    }
    
    //menu text
    sf::Text menuText;
    menuText.setFont(font);
    menuText.setString("CLICK SCREEN TO PLAY");
    menuText.setCharacterSize(40);
    menuText.setFillColor(sf::Color::Red);
    menuText.setPosition(COLS * CELL_SIZE / 2 - menuText.getLocalBounds().width / 2, (ROWS + 1) * CELL_SIZE - 100);
   
   //gameover text display
    sf::Text GameoverText;
    GameoverText.setFont(font);
    GameoverText.setCharacterSize(50);
    GameoverText.setFillColor(sf::Color::White);
    GameoverText.setPosition(COLS * CELL_SIZE / 2 - GameoverText.getLocalBounds().width / 2, (ROWS + 1) * CELL_SIZE / 2 - GameoverText.getLocalBounds().height / 2);

   //main game loop
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            } else if (gameState == Menu && event.type == sf::Event::MouseButtonPressed) {
                gameState = Play;
            } else if (gameState == Play && event.type == sf::Event::MouseButtonPressed) {
                int col = event.mouseButton.x / CELL_SIZE;
                if (col >= 0 && col < COLS && DropToken(col)) {
                    if (CheckWin(CurrentPlayer)) {
                        std::stringstream ss;
                        ss << "Player " << CurrentPlayer << " WINS!";
                        GameoverText.setString(ss.str());
                        GameoverText.setPosition(COLS * CELL_SIZE / 2 - GameoverText.getLocalBounds().width / 2, (ROWS + 1) * CELL_SIZE / 2 - GameoverText.getLocalBounds().height / 2);
                        gameState = Gameover;
                    }
                    CurrentPlayer = (CurrentPlayer == 1) ? 2 : 1;
                }
            }
        }

        window.clear(sf::Color::Blue);

        if (gameState == Menu) {
            window.draw(menuSprite);
            window.draw(menuText);
        } else if (gameState == Play) {
            DrawBoard(window);
            cursorToken.setPosition(sf::Mouse::getPosition(window).x - TOKEN_RADIUS, TOKEN_RADIUS / 2);
            cursorToken.setFillColor((CurrentPlayer == 1) ? P1_COLOR : P2_COLOR);
            window.draw(cursorToken);
        } else if (gameState == Gameover) {
            window.draw(GameoverText);
        }

        window.display();
    }

    return 0;
}
