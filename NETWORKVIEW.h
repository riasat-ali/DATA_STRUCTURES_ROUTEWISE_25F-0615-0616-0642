#ifndef NETWORKVIEW_H
#define NETWORKVIEW_H

#include <SFML/Graphics.hpp>
#include <cmath>
#include <iostream>
#include <string>
#include "LINKEDLIST.h"
#include "MODULE5.h"
#include "MODULE8.h"

const float MAP_WIDTH = 1000;
const float MAP_HEIGHT = 700;
const float MAP_PI = 3.14159265f;

bool tryFont(sf::Font& font, string path)
{
#if SFML_VERSION_MAJOR >= 3
    return font.openFromFile(path);
#else
    return font.loadFromFile(path);
#endif
}

bool loadMapFont(sf::Font& font)
{
    if (tryFont(font, "C:/Windows/Fonts/arial.ttf") == true)
    {
        return true;
    }
    if (tryFont(font, "arial.ttf") == true)
    {
        return true;
    }
    if (tryFont(font, "C:/Windows/Fonts/segoeui.ttf") == true)
    {
        return true;
    }
    if (tryFont(font, "C:/Windows/Fonts/calibri.ttf") == true)
    {
        return true;
    }
    if (tryFont(font, "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf") == true)
    {
        return true;
    }
    if (tryFont(font, "/System/Library/Fonts/Supplemental/Arial.ttf") == true)
    {
        return true;
    }
    return false;
}

void drawText(sf::RenderTarget& target, sf::Font& font, string content, float x, float y, int size, sf::Color color, int align)
{
#if SFML_VERSION_MAJOR >= 3
    sf::Text text(font, content, size);
#else
    sf::Text text(content, font, size);
#endif
    text.setFillColor(color);
    if (align != 0)
    {
        sf::FloatRect bounds = text.getLocalBounds();
#if SFML_VERSION_MAJOR >= 3
        float left = bounds.position.x;
        float top = bounds.position.y;
        float width = bounds.size.x;
        float height = bounds.size.y;
#else
        float left = bounds.left;
        float top = bounds.top;
        float width = bounds.width;
        float height = bounds.height;
#endif
        float originX = left + width / 2;
        if (align == 2)
        {
            originX = left;
        }
        if (align == 3)
        {
            originX = left + width;
        }
        text.setOrigin(sf::Vector2f(originX, top + height / 2));
    }
    text.setPosition(sf::Vector2f(x, y));
    target.draw(text);
}

void drawLine(sf::RenderTarget& target, float x1, float y1, float x2, float y2, float thickness, sf::Color color)
{
    float dx = x2 - x1;
    float dy = y2 - y1;
    float length = std::sqrt(dx * dx + dy * dy);
    float angle = std::atan2(dy, dx) * 180 / MAP_PI;
    sf::RectangleShape line(sf::Vector2f(length, thickness));
    line.setFillColor(color);
    line.setOrigin(sf::Vector2f(0, thickness / 2));
    line.setPosition(sf::Vector2f(x1, y1));
#if SFML_VERSION_MAJOR >= 3
    line.setRotation(sf::degrees(angle));
#else
    line.setRotation(angle);
#endif
    target.draw(line);
}

void drawCircle(sf::RenderTarget& target, float x, float y, float radius, sf::Color fill, sf::Color outline)
{
    sf::CircleShape circle(radius);
    circle.setFillColor(fill);
    circle.setOutlineThickness(3);
    circle.setOutlineColor(outline);
    circle.setOrigin(sf::Vector2f(radius, radius));
    circle.setPosition(sf::Vector2f(x, y));
    target.draw(circle);
}

float nodeAngle(int index, int total)
{
    return -MAP_PI / 2 + 2 * MAP_PI * index / total;
}

float mapRadius()
{
    return 235;
}

float nodeX(int index, int total)
{
    return MAP_WIDTH / 2 + mapRadius() * std::cos(nodeAngle(index, total));
}

float nodeY(int index, int total)
{
    return MAP_HEIGHT / 2 - 15 + mapRadius() * std::sin(nodeAngle(index, total));
}

bool onRoute(LinkedList<int>& route, int a, int b)
{
    ListNode<int>* current = route.getHead();
    while (current != nullptr && current->next != nullptr)
    {
        if ((current->data == a && current->next->data == b) || (current->data == b && current->next->data == a))
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool nodeOnRoute(LinkedList<int>& route, int index)
{
    ListNode<int>* current = route.getHead();
    while (current != nullptr)
    {
        if (current->data == index)
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

bool inTree(LinkedList<MSTEdge>& tree, int a, int b)
{
    ListNode<MSTEdge>* current = tree.getHead();
    while (current != nullptr)
    {
        if ((current->data.from == a && current->data.to == b) || (current->data.from == b && current->data.to == a))
        {
            return true;
        }
        current = current->next;
    }
    return false;
}

void drawNetwork(sf::RenderTarget& target, sf::Font& font, CityNetwork& network, LinkedList<int>& route, long long routeDistance,
    LinkedList<MSTEdge>& tree, long long treeCost, int mode)
{
    target.clear(sf::Color(28, 32, 40));
    int total = network.getLocationCount();

    sf::Color roadColor(110, 118, 135);
    sf::Color routeColor(255, 160, 40);
    sf::Color treeColor(70, 200, 120);
    sf::Color nodeColor(60, 120, 220);
    sf::Color textColor(235, 238, 245);

    for (int i = 0; i < total; i++)
    {
        for (int j = i + 1; j < total; j++)
        {
            int weight = network.getWeight(i, j);
            if (weight == 0)
            {
                continue;
            }
            bool highlighted = false;
            sf::Color color = roadColor;
            float thickness = 2;
            if (mode == 2 && onRoute(route, i, j) == true)
            {
                highlighted = true;
                color = routeColor;
            }
            if (mode == 3 && inTree(tree, i, j) == true)
            {
                highlighted = true;
                color = treeColor;
            }
            if (highlighted == true)
            {
                thickness = 6;
            }
            drawLine(target, nodeX(i, total), nodeY(i, total), nodeX(j, total), nodeY(j, total), thickness, color);
        }
    }

    for (int i = 0; i < total; i++)
    {
        for (int j = i + 1; j < total; j++)
        {
            int weight = network.getWeight(i, j);
            if (weight == 0)
            {
                continue;
            }
            float middleX = (nodeX(i, total) + nodeX(j, total)) / 2;
            float middleY = (nodeY(i, total) + nodeY(j, total)) / 2;
            drawCircle(target, middleX, middleY, 12, sf::Color(28, 32, 40), sf::Color(28, 32, 40));
            drawText(target, font, to_string(weight), middleX, middleY, 14, textColor, 1);
        }
    }

    for (int i = 0; i < total; i++)
    {
        sf::Color fill = nodeColor;
        sf::Color outline(200, 215, 245);
        if (mode == 2 && nodeOnRoute(route, i) == true)
        {
            fill = routeColor;
            outline = sf::Color(255, 225, 170);
        }
        float x = nodeX(i, total);
        float y = nodeY(i, total);
        drawCircle(target, x, y, 20, fill, outline);
        drawText(target, font, to_string(i), x, y, 16, sf::Color(255, 255, 255), 1);

        float angle = nodeAngle(i, total);
        float side = std::cos(angle);
        if (side > 0.3)
        {
            drawText(target, font, network.getName(i), x + 30, y, 16, textColor, 2);
        }
        else if (side < -0.3)
        {
            drawText(target, font, network.getName(i), x - 30, y, 16, textColor, 3);
        }
        else if (std::sin(angle) < 0)
        {
            drawText(target, font, network.getName(i), x, y - 36, 16, textColor, 1);
        }
        else
        {
            drawText(target, font, network.getName(i), x, y + 36, 16, textColor, 1);
        }
    }

    string title = "City delivery network";
    string info = "Locations: " + to_string(total) + "   Roads: " + to_string(network.getRoadCount());
    if (mode == 2)
    {
        title = "Shortest delivery route";
        if (route.isEmpty() == true)
        {
            info = "No route selected (or no route exists). Choose a source and destination in the menu first.";
        }
        else
        {
            info = "Route: ";
            ListNode<int>* current = route.getHead();
            while (current != nullptr)
            {
                info = info + network.getName(current->data);
                if (current->next != nullptr)
                {
                    info = info + " -> ";
                }
                current = current->next;
            }
            info = info + "   Total: " + to_string(routeDistance) + " km";
        }
    }
    else if (mode == 3)
    {
        title = "Minimum spanning tree";
        info = "Roads selected: " + to_string(tree.size()) + "   Total cost: " + to_string(treeCost) + " km";
    }
    drawText(target, font, title, 20, 22, 26, sf::Color(255, 255, 255), 0);
    drawText(target, font, info, 20, MAP_HEIGHT - 62, 17, textColor, 0);
    drawText(target, font, "[1] Network    [2] Shortest route    [3] Minimum spanning tree    [Esc] Close", 20, MAP_HEIGHT - 32, 16,
        sf::Color(150, 160, 180), 0);
}

void showNetworkWindow(CityNetwork& network, LinkedList<int>& route, long long routeDistance, LinkedList<MSTEdge>& tree, long long treeCost)
{
    sf::Font font;
    if (loadMapFont(font) == false)
    {
        cout << "Could not load a font. Copy arial.ttf next to the program and try again." << endl;
        return;
    }
#if SFML_VERSION_MAJOR >= 3
    sf::RenderWindow window(sf::VideoMode({ 1000u, 700u }), "RouteWise - City Network");
#else
    sf::RenderWindow window(sf::VideoMode(1000, 700), "RouteWise - City Network");
#endif
    window.setFramerateLimit(30);
    int mode = 1;
    while (window.isOpen())
    {
#if SFML_VERSION_MAJOR >= 3
        while (const std::optional<sf::Event> event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const sf::Event::KeyPressed* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    window.close();
                }
                else if (key->code == sf::Keyboard::Key::Num1)
                {
                    mode = 1;
                }
                else if (key->code == sf::Keyboard::Key::Num2)
                {
                    mode = 2;
                }
                else if (key->code == sf::Keyboard::Key::Num3)
                {
                    mode = 3;
                }
            }
        }
#else
        sf::Event event;
        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }
            else if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                {
                    window.close();
                }
                else if (event.key.code == sf::Keyboard::Num1)
                {
                    mode = 1;
                }
                else if (event.key.code == sf::Keyboard::Num2)
                {
                    mode = 2;
                }
                else if (event.key.code == sf::Keyboard::Num3)
                {
                    mode = 3;
                }
            }
        }
#endif
        drawNetwork(window, font, network, route, routeDistance, tree, treeCost, mode);
        window.display();
    }
}

#endif