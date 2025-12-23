#ifndef GUI_H
#define GUI_H

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <memory>

// Simple button structure for UI
struct Button {
    sf::RectangleShape shape;
    std::string label;
    bool hovered;
    int id;
    
    Button(float x, float y, float width, float height, const std::string& text, int buttonId)
        : label(text), hovered(false), id(buttonId) {
        shape.setPosition(x, y);
        shape.setSize({width, height});
        shape.setFillColor(sf::Color::Blue);
    }
    
    bool isClicked(sf::Vector2f mousePos) const {
        return shape.getGlobalBounds().contains(mousePos);
    }
    
    void update(sf::Vector2f mousePos) {
        if (shape.getGlobalBounds().contains(mousePos)) {
            shape.setFillColor(sf::Color::Cyan);
            hovered = true;
        } else {
            shape.setFillColor(sf::Color::Blue);
            hovered = false;
        }
    }
    
    void draw(sf::RenderWindow& window, sf::Font& font) {
        window.draw(shape);
        
        sf::Text text(label, font, 12);
        text.setFillColor(sf::Color::White);
        sf::FloatRect textBounds = text.getLocalBounds();
        text.setPosition(
            shape.getPosition().x + (shape.getSize().x - textBounds.width) / 2,
            shape.getPosition().y + (shape.getSize().y - textBounds.height) / 2
        );
        window.draw(text);
    }
};

// Building visual representation
struct BuildingGUI {
    sf::CircleShape circle;
    std::string name;
    std::string buildingId;
    float x, y;
    
    BuildingGUI(const std::string& id, const std::string& bname, float posX, float posY)
        : name(bname), buildingId(id), x(posX), y(posY) {
        circle.setRadius(15.0f);
        circle.setPosition(posX - 15, posY - 15);
        circle.setFillColor(sf::Color::Green);
        circle.setOutlineColor(sf::Color::Black);
        circle.setOutlineThickness(2.0f);
    }
    
    bool isClicked(sf::Vector2f mousePos) const {
        return circle.getGlobalBounds().contains(mousePos);
    }
    
    void highlight() {
        circle.setFillColor(sf::Color::Yellow);
    }
    
    void normal() {
        circle.setFillColor(sf::Color::Green);
    }
    
    void draw(sf::RenderWindow& window) {
        window.draw(circle);
    }
};

// Exit visual representation
struct ExitGUI {
    sf::RectangleShape shape;
    std::string name;
    float x, y;
    
    ExitGUI(const std::string& ename, float posX, float posY)
        : name(ename), x(posX), y(posY) {
        shape.setSize({20.0f, 20.0f});
        shape.setPosition(posX - 10, posY - 10);
        shape.setFillColor(sf::Color::Red);
        shape.setOutlineColor(sf::Color::Black);
        shape.setOutlineThickness(2.0f);
    }
    
    void draw(sf::RenderWindow& window) {
        window.draw(shape);
    }
};

#endif
