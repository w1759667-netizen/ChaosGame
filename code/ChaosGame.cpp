// Partner: No partner
// Extra Credit: Supports triangle through decagon Chaos Game polygons.
// For square and higher, the same vertex is not selected twice in a row.

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace sf;
using namespace std;

float getRatio(int vertexCount)
{
    if (vertexCount == 3) return 0.5f;
    if (vertexCount == 4) return 0.5f;
    if (vertexCount == 5) return 0.618f;
    if (vertexCount == 6) return 0.667f;
    if (vertexCount == 7) return 0.692f;
    if (vertexCount == 8) return 0.707f;
    if (vertexCount == 9) return 0.742f;
    if (vertexCount == 10) return 0.764f;

    return 0.5f;
}

string getShapeName(int vertexCount)
{
    if (vertexCount == 3) return "Triangle";
    if (vertexCount == 4) return "Square";
    if (vertexCount == 5) return "Pentagon";
    if (vertexCount == 6) return "Hexagon";
    if (vertexCount == 7) return "Heptagon";
    if (vertexCount == 8) return "Octagon";
    if (vertexCount == 9) return "Nonagon";
    if (vertexCount == 10) return "Decagon";

    return "Polygon";
}

void resetGame(vector<Vector2f>& vertices, vector<Vector2f>& points, int& lastVertexIndex)
{
    vertices.clear();
    points.clear();
    lastVertexIndex = -1;
}

int main()
{
    srand(time(0));

    VideoMode vm(1920, 1080);
    RenderWindow window(vm, "Chaos Game Extra Credit!!", Style::Default);
    window.setFramerateLimit(60);

    vector<Vector2f> vertices;
    vector<Vector2f> points;

    int vertexCount = 3;
    int lastVertexIndex = -1;

    Font font;
    if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"))
    {
        cout << "Could not load font." << endl;
    }

    Text instructions;
    instructions.setFont(font);
    instructions.setCharacterSize(26);
    instructions.setFillColor(Color::White);
    instructions.setPosition(30, 30);

    while (window.isOpen())
    {
        Event event;

        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
            {
                window.close();
            }

            if (event.type == Event::KeyPressed)
            {
                if (event.key.code == Keyboard::Escape)
                {
                    window.close();
                }

                if (event.key.code == Keyboard::R)
                {
                    resetGame(vertices, points, lastVertexIndex);
                }

                if (points.size() == 0)
                {
                    if (event.key.code == Keyboard::Num3 || event.key.code == Keyboard::Numpad3)
                    {
                        vertexCount = 3;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                    else if (event.key.code == Keyboard::Num4 || event.key.code == Keyboard::Numpad4)
                    {
                        vertexCount = 4;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                    else if (event.key.code == Keyboard::Num5 || event.key.code == Keyboard::Numpad5)
                    {
                        vertexCount = 5;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                    else if (event.key.code == Keyboard::Num6 || event.key.code == Keyboard::Numpad6)
                    {
                        vertexCount = 6;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                    else if (event.key.code == Keyboard::Num7 || event.key.code == Keyboard::Numpad7)
                    {
                        vertexCount = 7;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                    else if (event.key.code == Keyboard::Num8 || event.key.code == Keyboard::Numpad8)
                    {
                        vertexCount = 8;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                    else if (event.key.code == Keyboard::Num9 || event.key.code == Keyboard::Numpad9)
                    {
                        vertexCount = 9;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                    else if (event.key.code == Keyboard::Num0 || event.key.code == Keyboard::Numpad0)
                    {
                        vertexCount = 10;
                        resetGame(vertices, points, lastVertexIndex);
                    }
                }
            }

            if (event.type == Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == Mouse::Left)
                {
                    Vector2f mousePoint(event.mouseButton.x, event.mouseButton.y);

                    cout << "mouse x: " << event.mouseButton.x << endl;
                    cout << "mouse y: " << event.mouseButton.y << endl;

                    if (vertices.size() < static_cast<size_t>(vertexCount))
                    {
                        vertices.push_back(mousePoint);
                    }
                    else if (points.size() == 0)
                    {
                        points.push_back(mousePoint);
                    }
                }
            }
        }

        if (points.size() > 0 && vertices.size() == static_cast<size_t>(vertexCount))
        {
            float ratio = getRatio(vertexCount);

            for (int i = 0; i < 500; i++)
            {
                int randomIndex = rand() % vertexCount;

                // Extra credit rule:
                // From square onward, do not use the same vertex twice in a row.
                if (vertexCount >= 4)
                {
                    while (randomIndex == lastVertexIndex)
                    {
                        randomIndex = rand() % vertexCount;
                    }
                }

                Vector2f lastPoint = points[points.size() - 1];
                Vector2f chosenVertex = vertices[randomIndex];

                Vector2f newPoint;
                newPoint.x = lastPoint.x + ratio * (chosenVertex.x - lastPoint.x);
                newPoint.y = lastPoint.y + ratio * (chosenVertex.y - lastPoint.y);

                points.push_back(newPoint);
                lastVertexIndex = randomIndex;
            }
        }

        window.clear();

        stringstream ss;

        ss << "Chaos Game Extra Credit\n";
        ss << "Current shape: " << getShapeName(vertexCount)
           << " (" << vertexCount << " vertices)\n";
        ss << "Ratio: " << getRatio(vertexCount) << "\n\n";

        ss << "Press 3-9 to choose vertices, or 0 for decagon.\n";
        ss << "Press R to reset. Press ESC to quit.\n\n";

        if (vertices.size() < static_cast<size_t>(vertexCount))
        {
            ss << "Click vertices for the " << getShapeName(vertexCount) << ".\n";
            ss << "Vertices selected: " << vertices.size() << " / " << vertexCount;
        }
        else if (points.size() == 0)
        {
            ss << "Now click one more point to choose the starting point.";
        }
        else
        {
            ss << "Chaos Game running.\n";
            ss << "Points generated: " << points.size();
        }

        instructions.setString(ss.str());
        window.draw(instructions);

        for (size_t i = 0; i < vertices.size(); i++)
        {
            RectangleShape rect(Vector2f(10, 10));
            rect.setPosition(vertices[i].x - 5, vertices[i].y - 5);
            rect.setFillColor(Color::Blue);
            window.draw(rect);
        }

        for (size_t i = 0; i < points.size(); i++)
        {
            RectangleShape pointShape(Vector2f(1, 1));
            pointShape.setPosition(points[i]);
            pointShape.setFillColor(Color::Green);
            window.draw(pointShape);
        }

        window.display();
    }

    return 0;
}