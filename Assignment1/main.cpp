#include <SFML/Graphics.hpp>
#include <iostream>
using namespace std;

int main(){
    
    //making a window with a ball
    sf::RenderWindow window(sf::VideoMode({800, 600}), "First Window");
    sf::CircleShape circle({30});
    sf::Vector2f velocity({3.f, 3.f});
    sf::RectangleShape rectangle({120, 20});
   
    circle.setPosition({100, 100});
    rectangle.setPosition({340, 560});
    window.setFramerateLimit({60});
    int count = 0;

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
            cout<< "game over"<< endl;
            window.close();
        }
        
        //bounds
        auto circleBound = circle.getGlobalBounds();
        auto paddleBound = rectangle.getGlobalBounds();
        if(circleBound.findIntersection(paddleBound) && velocity.y > 0){ 
            velocity.y = -velocity.y;
            count++;
            cout << "Score: " << count << endl;
            velocity.x = velocity.x * 2;
            velocity.y = velocity.y * 2;
        }

        window.clear();
        window.draw(circle);
        window.draw(rectangle);
        window.display();
    }

    return 0;
}