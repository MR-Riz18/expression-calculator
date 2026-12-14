#pragma once
// TreeDrawer.h — draws the expression tree in the SFML window (Phase 5: SFML drawing). SFML 3 style.
#include <SFML/Graphics.hpp>
#include <array>
#include <iostream>
#include <optional>
#include "TreeLayout.h"
#include "ExpressionTree.h"
using namespace std;

inline bool loadFont(sf::Font &font) {
    const char *paths[] = {
        "C:\\Windows\\Fonts\\arial.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"   // only used when testing on Linux
    };
    for (const char *p : paths)
        if (font.openFromFile(p)) return true;
    return false;
}

inline void drawTree(sf::RenderTarget &target, const TreeLayout &L, const sf::Font *font) {
    // 1. Lines first, so circles sit on top of them.
    for (const PlacedNode &p : L.nodes) {
        if (p.parent < 0) continue;
        const PlacedNode &par = L.nodes[p.parent];
        array<sf::Vertex, 2> line = {
            sf::Vertex{{par.x, par.y}, sf::Color(170, 170, 170)},
            sf::Vertex{{p.x, p.y}, sf::Color(170, 170, 170)}
        };
        target.draw(line.data(), 2, sf::PrimitiveType::Lines);
    }

    // 2. Circles with the value inside.
    for (const PlacedNode &p : L.nodes) {
        sf::CircleShape circle(L.radius);
        circle.setOrigin({L.radius, L.radius});
        circle.setPosition({p.x, p.y});
        bool isVar = !p.isOperator && isNameStart(p.text[0]);
        if (p.isOperator)  circle.setFillColor(sf::Color(230, 140, 40));   // orange: operators
        else if (isVar)    circle.setFillColor(sf::Color(70, 180, 110));   // green: variables
        else               circle.setFillColor(sf::Color(70, 130, 220));   // blue: numbers
        circle.setOutlineThickness(2.f);
        circle.setOutlineColor(sf::Color::White);
        target.draw(circle);

        if (font) {
            sf::Text text(*font, p.text, static_cast<unsigned>(L.radius * 0.9f));
            text.setFillColor(sf::Color::White);
            sf::FloatRect b = text.getLocalBounds();
            // Shrink long names/numbers so they stay inside the circle.
            float maxW = L.radius * 1.7f;
            if (b.size.x > maxW) text.setScale({maxW / b.size.x, maxW / b.size.x});
            text.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
            text.setPosition({p.x, p.y});
            target.draw(text);
        }
    }
}

// Opens a 1000x700 window and shows the tree until it is closed (Esc or the X button).
inline void showTree(const ExpressionTree &tree, const string &title) {
    const float W = 1000.f, H = 700.f;
    sf::Font font;
    bool haveFont = loadFont(font);
    if (!haveFont)
        cout << "Could not load font C:\\Windows\\Fonts\\arial.ttf, numbers will not show. Check this path.\n";

    TreeLayout L = computeLayout(tree.getRoot(), W, H);

    sf::RenderWindow window(sf::VideoMode({1000, 700}), "Expression Tree: " + title);
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (const optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (const auto *key = event->getIf<sf::Event::KeyPressed>())
                if (key->code == sf::Keyboard::Key::Escape) window.close();
        }
        window.clear(sf::Color(30, 30, 30));
        drawTree(window, L, haveFont ? &font : nullptr);
        window.display();
    }
}

// Saves the picture to a PNG (used for the report screenshot).
inline bool saveTreePng(const ExpressionTree &tree, const string &file) {
    sf::Font font;
    bool haveFont = loadFont(font);
    TreeLayout L = computeLayout(tree.getRoot(), 1000.f, 700.f);
    sf::RenderTexture rt(sf::Vector2u{1000u, 700u});
    rt.clear(sf::Color(30, 30, 30));
    drawTree(rt, L, haveFont ? &font : nullptr);
    rt.display();
    return rt.getTexture().copyToImage().saveToFile(file);
}
