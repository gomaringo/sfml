#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <vector>


using namespace std;

string prosliClick="nista";

int score=0;

struct TijeloZmije
{
    sf::RectangleShape shape;
    float x;
    float y;
    float speed = 20;
};

struct Jabuka
{
    sf::RectangleShape shape;
    float x;
    float y;
};

int main()
{
    sf::RenderWindow window(sf::VideoMode(800, 800), "Zmija");
    window.setFramerateLimit(10);
    vector <TijeloZmije> zmija;



    sf::Event event;
    sf::Clock clock;

    int ax=rand()%800-20;

    Jabuka jabuka;
    jabuka.x=ax;
    jabuka.y=ax;
    jabuka.shape=sf::RectangleShape(sf::Vector2f(20.f,20.f));
    jabuka.shape.setFillColor(sf::Color(255, 0, 0));
    jabuka.shape.setOutlineColor(sf::Color(255, 0, 0));
    jabuka.shape.setOutlineThickness(0.f);
    jabuka.shape.setPosition(jabuka.x, jabuka.y);

    for (int i=0;i<=20;i++){
        TijeloZmije tijeloZmije;
        tijeloZmije.x=400-20*i+1;
        tijeloZmije.y=400-20*i+1;
        tijeloZmije.shape=sf::RectangleShape(sf::Vector2f(20.f,20.f));
        tijeloZmije.shape.setFillColor(sf::Color(50, 210, 50));
        tijeloZmije.shape.setOutlineColor(sf::Color(20, 100, 20));
        tijeloZmije.shape.setOutlineThickness(0.f);
        tijeloZmije.shape.setPosition(tijeloZmije.x, tijeloZmije.y);
        zmija.push_back(tijeloZmije);
    }



    while (window.isOpen()){

        float dt = clock.restart().asSeconds();

        window.clear(sf::Color(30, 30, 30));
        bool click=false;
        while (window.pollEvent(event))
        {
            click=true;
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::KeyPressed)
            {
                for (int i=zmija.size()-1;i>0;i--){
                    zmija[i].x=zmija[i-1].x;
                    zmija[i].y=zmija[i-1].y;
                    zmija[i].shape.setPosition(zmija[i].x, zmija[i].y);
                }
                if (event.key.code == sf::Keyboard::Up and prosliClick!="up" and prosliClick!="down")
                {
                    zmija[0].y -= zmija[0].speed;// * dt;
                    zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
                    prosliClick="up";
                }
                if (event.key.code == sf::Keyboard::Down and prosliClick!="down" and prosliClick!="up")
                {
                    zmija[0].y += zmija[0].speed;// * dt;
                    zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
                    prosliClick="down";
                }
                if (event.key.code == sf::Keyboard::Left and prosliClick!="left" and prosliClick!="right")
                {
                    zmija[0].x -= zmija[0].speed;// * dt;
                    zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
                    prosliClick="left";
                }
                if (event.key.code == sf::Keyboard::Right and prosliClick!="right" and prosliClick!="left")
                {
                    zmija[0].x += zmija[0].speed;// * dt;
                    zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
                    prosliClick="right";
                }



                for (int i=2;i<zmija.size();i++){
                    if (zmija[0].shape.getGlobalBounds().intersects(zmija[i].shape.getGlobalBounds()) or zmija[0].x>=800 or zmija[0].y>=800 or zmija[0].x<=0 or zmija[0].y<=0){
                        window.close();
                    }
                }



                for (int i=0;i<zmija.size();i++){
                    if (zmija[i].shape.getGlobalBounds().intersects(jabuka.shape.getGlobalBounds())){
                        score++;
                        int ax=rand()%800-20;
                        int ay=rand()%800-20;
                        jabuka.x=ax;
                        jabuka.y=ay;
                        jabuka.shape=sf::RectangleShape(sf::Vector2f(20.f,20.f));
                        jabuka.shape.setFillColor(sf::Color(255, 0, 0));
                        jabuka.shape.setOutlineColor(sf::Color(255, 0, 0));
                        jabuka.shape.setOutlineThickness(0.f);
                        jabuka.shape.setPosition(jabuka.x, jabuka.y);


                        TijeloZmije tijeloZmije;
                        tijeloZmije.x=zmija[zmija.size()-1].x-20;
                        tijeloZmije.y=zmija[zmija.size()-1].y-20;
                        tijeloZmije.shape=sf::RectangleShape(sf::Vector2f(20.f,20.f));
                        tijeloZmije.shape.setFillColor(sf::Color(50, 210, 50));
                        tijeloZmije.shape.setOutlineColor(sf::Color(20, 100, 20));
                        tijeloZmije.shape.setOutlineThickness(0.f);
                        tijeloZmije.shape.setPosition(tijeloZmije.x, tijeloZmije.y);
                        zmija.push_back(tijeloZmije);
                    }
                }
            }
        }

        if (click == false and prosliClick!="nista"){
            for (int i=zmija.size()-1;i>0;i--){
                zmija[i].x=zmija[i-1].x;
                zmija[i].y=zmija[i-1].y;
                zmija[i].shape.setPosition(zmija[i].x, zmija[i].y);
            }
            if (prosliClick == "up"){
                zmija[0].y -= zmija[0].speed;// * dt;
                zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
            }
            if (prosliClick == "down"){
                zmija[0].y += zmija[0].speed; //* dt;
                zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
            }
            if (prosliClick == "left"){
                zmija[0].x -= zmija[0].speed;// * dt;
                zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
            }
            if (prosliClick == "right"){
                zmija[0].x += zmija[0].speed;// * dt;
                zmija[0].shape.setPosition(zmija[0].x, zmija[0].y);
            }




            for (int i=2;i<zmija.size();i++){
                    if (zmija[0].shape.getGlobalBounds().intersects(zmija[i].shape.getGlobalBounds()) or zmija[0].x>=800 or zmija[0].y>=800 or zmija[0].x<=0 or zmija[0].y<=0){
                        window.close();
                   }
            }




            for (int i=0;i<zmija.size();i++){
                if (zmija[i].shape.getGlobalBounds().intersects(jabuka.shape.getGlobalBounds())){
                    score++;
                    int ax=rand()%800-20;
                    int ay=rand()%800-20;
                    jabuka.x=ax;
                    jabuka.y=ay;
                    jabuka.shape=sf::RectangleShape(sf::Vector2f(20.f,20.f));
                    jabuka.shape.setFillColor(sf::Color(255, 0, 0));
                    jabuka.shape.setOutlineColor(sf::Color(255, 0, 0));
                    jabuka.shape.setOutlineThickness(0.f);
                    jabuka.shape.setPosition(jabuka.x, jabuka.y);


                    TijeloZmije tijeloZmije;
                    tijeloZmije.x=zmija[zmija.size()-1].x-20;
                    tijeloZmije.y=zmija[zmija.size()-1].y-20;
                    tijeloZmije.shape=sf::RectangleShape(sf::Vector2f(20.f,20.f));
                    tijeloZmije.shape.setFillColor(sf::Color(50, 210, 50));
                    tijeloZmije.shape.setOutlineColor(sf::Color(20, 100, 20));
                    tijeloZmije.shape.setOutlineThickness(0.f);
                    tijeloZmije.shape.setPosition(tijeloZmije.x, tijeloZmije.y);
                    zmija.push_back(tijeloZmije);
                }
            }


        }



        for (int i=0;i<zmija.size();i++){
            window.draw(zmija[i].shape);
        }
        window.draw(jabuka.shape);
        window.display();
    }

}
