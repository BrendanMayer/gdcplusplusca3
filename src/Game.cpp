#include "Game.hpp"
Game::Game():window(sf::VideoMode(960,540),"Crafty Rogue"){ window.setFramerateLimit(60); }
void Game::run(){
    while(window.isOpen()){
        sf::Event e;
        while(window.pollEvent(e)){
            if(e.type==sf::Event::Closed) window.close();
        }
        window.clear();
        window.display();
    }
}
