#include <algorithm>
#include <ctime>
#include <iostream>
#include <SFML/Graphics.hpp>
#include <type_traits>
#include "SFML/Graphics/Color.hpp"
#include "SFML/Graphics/Rect.hpp"
#include "SFML/Graphics/RectangleShape.hpp"
#include "SFML/Graphics/RenderTarget.hpp"
#include "SFML/Graphics/Texture.hpp"
#include "SFML/System/Vector2.hpp"
#include "SFML/Window/Event.hpp"
#include "SFML/Window/VideoMode.hpp"
#include "imgui-SFML.h"
#include <cmath>
#include <unordered_set>
#include <vector>
#include "imgui.h"

using namespace sf;
using namespace std;

RenderWindow window(VideoMode({512, 512}), "SFML works");
sf::Clock deltaClock;
CircleShape circle(256.f);

void init();

Texture pieces;
Color white = Color(255, 241, 182);
Color black = Color(174, 123, 91);

void displayBoard(RenderWindow& window);



enum PIECE
{
    KING_W,
    QUEEN_W,
    BISHOP_W,
    KNIGHT_W,
    ROOK_W,
    PAWN_W,
    KING_B,
    QUEEN_B,
    BISHOP_B,
    KNIGHT_B,
    ROOK_B,
    PAWN_B,
    NONE
};

int heldPiece = NONE;
sf::Vector2i helpPiecePos;

float squareSize = 0.f;

vector<vector<int>> game; 

bool isWhiteTurn = false;

void setGame();
bool canMove(int piece, sf::Vector2i originPos, sf::Vector2i endPos);

int main()
{
    init();
    while(window.isOpen())
    {
        while(optional<sf::Event> e = window.pollEvent())
        {
            ImGui::SFML::ProcessEvent(window, *e);
            if(e->is<Event::Closed>())window.close();
            if(e->is<Event::Resized>())
            {

                window.setView(View(FloatRect({0, 0}, (Vector2f)e->getIf<Event::Resized>()->size)));
                squareSize = window.getSize().y / 8.f;
            }
            sf::Vector2i mousepos = Mouse::getPosition(window);
            int y = floor(mousepos.y / squareSize);
            int x = floor(mousepos.x / squareSize);
            if(e->is<Event::MouseButtonPressed>())
            {
                
                if(e->getIf<Event::MouseButtonPressed>() -> button == Mouse::Button::Left)
                {

                    if(x >= 0 && x < 8 && y >= 0 && y < 8)
                    {
                        heldPiece = game[y][x];
                        helpPiecePos = sf::Vector2i(x, y);
                        game[y][x] = NONE;
                    }
                        
                }
            }
            else if(e->is<Event::MouseButtonReleased>() && heldPiece != NONE)
            {
                if(canMove(heldPiece, helpPiecePos, sf::Vector2i(x, y)))
                {
                    game[y][x] = heldPiece;
                    //game[helpPiecePos.y][helpPiecePos.x] = heldPiece;
                }
                else
                    game[helpPiecePos.y][helpPiecePos.x] = heldPiece;
                heldPiece = NONE;
            }
        }

        ImGui::SFML::Update(window, deltaClock.restart());
        //ImGui::ShowDemoWindow();
        //ImGui::Begin("Hello, world!");
        //ImGui::Button("Look at this pretty button");
        //ImGui::End();
        

        window.clear();
        displayBoard(window);
        ImGui::SFML::Render(window);

        window.display();
    }
    return 0;
}

void setGame()
{
    isWhiteTurn = true;
    game = {
        {ROOK_B, KNIGHT_B, BISHOP_B, QUEEN_B, KING_B, BISHOP_B, KNIGHT_B, ROOK_B},
        {PAWN_B, PAWN_B,   PAWN_B,   PAWN_B,  PAWN_B, PAWN_B,   PAWN_B,   PAWN_B},
        {NONE,   NONE,     NONE,     NONE,    NONE,   NONE,     NONE,     NONE},
        {NONE,   NONE,     NONE,     NONE,    NONE,   NONE,     NONE,     NONE},
        {NONE,   NONE,     NONE,     NONE,    NONE,   NONE,     NONE,     NONE},
        {NONE,   NONE,     NONE,     NONE,    NONE,   NONE,     NONE,     NONE},
        {PAWN_W, PAWN_W,   PAWN_W,   PAWN_W,  PAWN_W, PAWN_W,   PAWN_W,   PAWN_W},
        {ROOK_W, KNIGHT_W, BISHOP_W, QUEEN_W, KING_W, BISHOP_W, KNIGHT_W, ROOK_W}
    };
}

void displayBoard(RenderWindow& window)
{
    RectangleShape rect({squareSize, squareSize});
    RectangleShape piece({squareSize, squareSize});
    int spriteSheetSquare = pieces.getSize().y / 2 ;
    piece.setTexture(&pieces);
    for(int i = 0; i < 8; i++)
    {
        for(int j = 0; j < 8; j++)
        {
            if(j%2 == 0 && i%2==1 || i % 2 == 0 && j%2 == 1)
                rect.setFillColor(black);
            else
                rect.setFillColor(white);
            rect.setPosition({squareSize * j, squareSize * i});
            window.draw(rect);
            int p = game[i][j];
            if( p != NONE)
            {
                piece.setPosition({squareSize * j, squareSize * i});
                piece.setTextureRect(IntRect({p%6 * spriteSheetSquare, (int)floor(p/6.f) * spriteSheetSquare}, {spriteSheetSquare, spriteSheetSquare}));
                window.draw(piece);
            }
        } 
    }
    if(heldPiece != NONE)
    {
        piece.setTextureRect(IntRect({heldPiece%6 * spriteSheetSquare, (int)floor(heldPiece/6.f) * spriteSheetSquare}, {spriteSheetSquare, spriteSheetSquare}));
        piece.setOrigin({squareSize/2.f, squareSize/2.f});
        piece.setPosition((sf::Vector2f)sf::Mouse::getPosition(window));
        window.draw(piece);
    }
}

void init()
{
    ImGui::SFML::Init(window);
    circle.setFillColor(Color::Green);
    window.setFramerateLimit(60);
    if(!pieces.loadFromFile("res/spriteSheet.png"))
        cout << "Couln't load pieces\n";
    setGame();
    squareSize = window.getSize().y / 8.f;
}

bool tryAdd(std::vector<sf::Vector2i>& vec, int x, int y, bool shouldBeNone)
{
    if(x < 0 || x >= 8 || y < 0 || y >=8)return false;
    bool canCapture = game[y][x] / 6 != heldPiece / 6;
    if((game[y][x] == NONE && shouldBeNone) || (game[y][x] != NONE && !shouldBeNone && canCapture))
    {
        vec.push_back({x, y});
        return true;
    }
    return false;
}
bool tryAdd(std::vector<sf::Vector2i>& vec, int x, int y)
{
    if(x < 0 || x >= 8 || y < 0 || y >=8)return false;
    bool canCapture = game[y][x] / 6 != heldPiece / 6;
    if(canCapture || game[y][x] == NONE)
    {
        vec.push_back({x, y});
        return true;
    }
    return false;
}

const sf::Vector2i orthogonal[4] = {
    {-1, 0},
    {1, 0},
    {0, 1},
    {0, -1}
};

const sf::Vector2i diagonal[4]
{
    {-1, -1},
    {1, -1},
    {-1, 1},
    {1, 1}
};

std::vector<sf::Vector2i> getPossiblePositions(int piece, sf::Vector2i pos)
{
    std::vector<sf::Vector2i> out = {};
    switch(piece)
    {
        case(PAWN_W):
            tryAdd(out, pos.x, pos.y-1, true);
            if(pos.y == 6)
                tryAdd(out, pos.x, pos.y-2, true);

            tryAdd(out, pos.x-1, pos.y-1, false);
            tryAdd(out, pos.x+1, pos.y-1, false);
        break;
        case(PAWN_B):
            tryAdd(out, pos.x, pos.y+1, true);
            if(pos.y == 1)
                tryAdd(out, pos.x, pos.y+2, true);

            tryAdd(out, pos.x-1, pos.y+1, false);
            tryAdd(out, pos.x+1, pos.y+1, false);
        break;
        case(KNIGHT_B):
        case(KNIGHT_W):
            tryAdd(out, pos.x+2, pos.y+1);
            tryAdd(out, pos.x+2, pos.y-1);
            tryAdd(out, pos.x-2, pos.y+1);
            tryAdd(out, pos.x-2, pos.y-1);
            tryAdd(out, pos.x+1, pos.y-2);
            tryAdd(out, pos.x-1, pos.y-2);
            tryAdd(out, pos.x-1, pos.y+2);
            tryAdd(out, pos.x+1, pos.y+2);
        break;
        case(QUEEN_B):
        case(QUEEN_W):
        {
            vector<bool> dirs = vector<bool>(8, false);
            for(int i = 0; i < 8; i++)
            {
                for(int j = 0; j < 4; j++)
                {
                    if(!dirs[j] && !tryAdd(out, pos.x + orthogonal[j].x * i, pos.y + orthogonal[j].y * i))
                        dirs[j] = true;
                }
                for(int j = 0; j < 4; j++)
                {
                    if(!dirs[j+4] && !tryAdd(out, pos.x + diagonal[j].x * i, pos.y + diagonal[j].y * i))
                        dirs[j+4] = true;
                }
            }
        }
        case(BISHOP_B):
        case(BISHOP_W):
        {
            for(int i = 0; i < 8; i++)
            {
                vector<bool> dirs = vector<bool>(8, false);
                for(int j = 0; j < 4; j++)
                {
                    if(!dirs[j] && !tryAdd(out, pos.x + diagonal[j].x * i, pos.y + diagonal[j].y * i))
                        dirs[j] = true;
                }
            }
        }
        break;
        case(ROOK_B):
        case(ROOK_W):
        {
            for(int i = 0; i < 8; i++)
            {
                vector<bool> dirs = vector<bool>(8, false);
                for(int j = 0; j < 4; j++)
                {
                    if(!dirs[j] && !tryAdd(out, pos.x + orthogonal[j].x * i, pos.y + orthogonal[j].y * i))
                        dirs[j] = true;
                }
            }

        }
        break;
        default:
        break;
    }
    return out;
} 

bool canMove(int piece, sf::Vector2i originPos, sf::Vector2i endPos)
{
    std::vector<sf::Vector2i> moves = getPossiblePositions(piece, originPos);
    for(auto& v: moves)
    {
        std::cout << v.x << "|" << v.y << "||"<< endPos.x << "|" << endPos.y <<  std::endl;
    }
    if(count(moves.begin(), moves.end(), endPos) == 1)
        return true;
    return false;
}


