// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

const float CHAOS_RATIO = 2.0f / 3.0f;

int main()
{
	srand(time(0));
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	
	vector<Vector2f> vertices;
	vector<Vector2f> points;

	//font
	Text messageText;
	Font font;
	font.loadFromFile("fonts/arial.ttf");
	messageText.setFont(font);
	messageText.setString("Click on any six points to create a hexagon, then click on a seventh point to start the chaos game.");
	messageText.setCharacterSize(25);
	messageText.setFillColor(Color::White);
	messageText.setPosition({ 480, 20 });


	while (window.isOpen())
	{
		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
		    if (event.type == Event::Closed)
		    {
					// Quit the game when the window is closed
					window.close();
		    }
		    if (event.type == sf::Event::MouseButtonPressed)
		    {
			if (event.mouseButton.button == sf::Mouse::Left)
			{
			    cout << "the left button was pressed" << endl;
			    cout << "mouse x: " << event.mouseButton.x << endl;
			    cout << "mouse y: " << event.mouseButton.y << endl;
	
			    if(vertices.size() < 6)
			    {
				vertices.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
			    }
			    else if(points.size() == 0)
			    {
				///fourth click
				///push back to points vector
				points.push_back(Vector2f(event.mouseButton.x, event.mouseButton.y));
			    }
			}
		    }
		}
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}
		/*
		****************************************
		Update
		****************************************
		*/
	
		int randInd = -1;
		//int prevInd = -1;

		if(points.size() > 0)
		{
			///generate more point(s)
			for (int i = 0; i < 100; i++) {
				/// select random vertex
				randInd = rand() % vertices.size();

				// do
				// {
				// 	randInd - rand() % vertices.size();
				// }	while (randInd == prevInd);
				// prevInd = randInd;

				/// calculate midpoint between random vertex and the last point in the vector
				float midX = points.back().x + (vertices[randInd].x - points.back().x) * CHAOS_RATIO;
				float midY = points.back().y + (vertices[randInd].y - points.back().y) * CHAOS_RATIO;
	
				///push back the newly generated coord.
				points.push_back(Vector2f(midX, midY));
			}
			
		}

		/*
		****************************************
		Draw
		****************************************
		*/
		window.clear();
		
		window.draw(messageText);

		for(int i = 0; i < vertices.size(); i++)
		{
		    RectangleShape rect(Vector2f(8,8));
		    rect.setPosition(Vector2f(vertices[i].x, vertices[i].y));
		    rect.setFillColor(Color::Blue);
		    window.draw(rect);
		}
		///TODO:  Draw points
		for (int i = 0; i < points.size(); i++)
		{
			RectangleShape rectPoint(Vector2f(2, 2));
			rectPoint.setPosition(Vector2f(points[i].x, points[i].y));
			rectPoint.setFillColor(Color::Blue);
			window.draw(rectPoint);
		}
		


		window.display();
	}
}
