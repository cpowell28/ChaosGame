// Include important C++ libraries here
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>

//Make the code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	// Create a video mode object
	VideoMode vm(1920, 1080);
	// Create and open a window for the game
	RenderWindow window(vm, "Chaos Game!!", Style::Default);
	
	vector<Vector2f> vertices;
	vector<Vector2f> points;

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
			    std::cout << "the left button was pressed" << std::endl;
			    std::cout << "mouse x: " << event.mouseButton.x << std::endl;
			    std::cout << "mouse y: " << event.mouseButton.y << std::endl;
	
			    if(vertices.size() < 3)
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
		// Draw some text



		//font
		Text messageText;
		Font font;
		font.loadFromFile("fonts/arial.ttf");
		messageText.setFont(font);
		messageText.setString("Click on any three points to create a triangle, then click on a fourth point to start the chaos game.");
		messageText.setCharacterSize(25);
		messageText.setFillColor(Color::White);
		messageText.setPosition({ 480, 20 });

	


		if(points.size() > 0)
		{
			for (int i = 0; i < 100; i++) {
				///generate more point(s)
				///select random vertex
				int vertSelect = rand() % 3;
				Vector2f randVert = vertices[vertSelect];
				///calculate midpoint between random vertex and the last point in the vector
				Vector2f lastPoint = points.back();
				//midpoint
				Vector2f midPoint = Vector2f(((randVert.x + lastPoint.x) / 2), ((randVert.y + lastPoint.y) / 2));
	
				///push back the newly generated coord.
				points.push_back(midPoint);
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
