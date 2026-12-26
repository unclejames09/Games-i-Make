#pragma once
#include <SFML/Graphics.hpp>

struct CTransform{
    sf::Vector2f position;
    sf::Vector2f velocity;
};

struct CCircle{
    sf::CircleShape circle;
};

struct CRect{
    sf::RectangleShape rectangle;
};

struct CBoundingBox{
    sf::Vector2f size;
};

struct CInput{
    
    bool left = false;  
    bool right = false;
};