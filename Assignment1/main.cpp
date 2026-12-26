#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;

int main(){
    
    //making a window with a ball
    sf::RenderWindow window(sf::VideoMode({800, 600}), "First Window");
    sf::CircleShape circle({30});
    sf::Vector2f velocity({3.f, 3.f});
    sf::RectangleShape rectangle({120, 20});
    sf::Font font("C:/Windows/Fonts/arial.ttf");
    sf::Text text(font);
      sf::Text score(font);
   
    circle.setPosition({100, 100});
    rectangle.setPosition({340, 560});
    window.setFramerateLimit({60});
    int count = 0;
    score.setString("Score: ");

    while(window.isOpen())
    {
        //events handling
        while(optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        //circle moving, bouncing and adding paddle movement
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left) && rectangle.getPosition().x > 0){
            rectangle.move({-6.f, 0.f});
        }
        if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right) && rectangle.getPosition().x + 120 < 800){
            rectangle.move({6.f, 0.f});
        }
       
        circle.move(velocity);
      
        if(circle.getPosition().x <= 0 || circle.getPosition().x + 60 >= 800){
            velocity.x = -velocity.x;
        }
        if(circle.getPosition().y <= 0){
            velocity.y = -velocity.y ;
        }
        if( circle.getPosition().y + 60 >= 600){
            text.setString("Game Over");
            text.setPosition({300, 300});
            text.setCharacterSize(40);
            window.clear();
            window.draw(text);
            window.display();
            circle.setPosition({100, 100});
            velocity.x = 3.f;
            velocity.y = 3.f;
            count = 0;
            score.setString("Score: " + std::to_string(count));
            sf::sleep(sf::seconds(2));
        }
        
        //bounds
        auto circleBound = circle.getGlobalBounds();
        auto paddleBound = rectangle.getGlobalBounds();
        if(circleBound.findIntersection(paddleBound) && velocity.y > 0){ 
            velocity.y = -velocity.y;
            count++;
            score.setString("Score: " + std::to_string(count));
            velocity.x = velocity.x * 2;
            velocity.y = velocity.y * 2;
        }

        window.clear();
        window.draw(circle);
        window.draw(rectangle);
        window.draw(score);
        window.display();
    }

    return 0;
}