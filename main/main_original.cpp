// original version from part 1 (used with renderer_original and solver_original)
#include <iostream>
#include <cstdlib>
#include <SFML/Graphics.hpp>
#include "solvers/solver_original.hpp"

static sf::Color getColor(float t) {
    const float r = sin(t);
    const float g = sin(t + 0.33f * 2.0f * M_PI);
    const float b = sin(t + 0.66f * 2.0f * M_PI);
    return {static_cast<uint8_t>(255.0f * r * r),
            static_cast<uint8_t>(255.0f * g * g),
            static_cast<uint8_t>(255.0f * b * b)};
}

float getRandom() {
    return static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
}

int main() {
    // Create window
    constexpr int window_width  = 1000;
    constexpr int window_height = 1000;

    sf::ContextSettings settings;
    settings.antialiasingLevel = 1;
    sf::RenderWindow window(sf::VideoMode(window_width, window_height), "Verlet", sf::Style::Default, settings);
    const int frame_rate = 60;
    window.setFramerateLimit(frame_rate);

    Solver solver;

    const int          max_objects    = 8000;
    const float        spawn_delay    = 0.005f;
    const sf::Vector2f spawn_position = {window_width / 2, 100.0f};
    const float        radius         = 6.0f;
    const float        min_radius     = 5.0f;
    const float        max_radius     = 8.0f;
    const float        spawn_velocity = 2000.0f;
    const float        max_angle      = M_PI * 0.5f;

    sf::Clock respawnClock, timer, fpstimer;
    sf::Font font;
    font.loadFromFile("../assets/JetBrainsMonoNL-Regular.ttf");

    // Main loop
    while (window.isOpen()) {
        sf::Event event{};
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed || sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
                window.close();
            }
        }
        // Spawn particles
        if (solver.getObjects().size() < max_objects && respawnClock.getElapsedTime().asSeconds() >= spawn_delay) {
            float t = timer.getElapsedTime().asSeconds();
            float rad = min_radius + getRandom() * (max_radius - min_radius);
            auto& object = solver.addObject(spawn_position, rad);
            
            object.color = getColor(t);
            float angle = M_PI * 0.5f + max_angle * sin(3 * t);
            solver.setObjectVelocity(object, spawn_velocity * sf::Vector2f{cos(angle), sin(angle)});
            respawnClock.restart();
        }
        // Detect mouse action
        if (sf::Mouse::isButtonPressed(sf::Mouse::Left)) {
            float ratio = window_width / window.getSize().x; // Correct for scaled window
            sf::Vector2f pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) * ratio;
            solver.mousePull(pos);
        }
        if (sf::Mouse::isButtonPressed(sf::Mouse::Right)) {
            float ratio = window_width / window.getSize().x; // Correct for scaled window
            sf::Vector2f pos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window)) * ratio;
            solver.mousePush(pos);
        }

        fpstimer.restart();
        solver.update();
        // Render objects
        // window.clear(sf::Color::Black);
        window.clear(sf::Color::White);
        // Draw objects
        sf::CircleShape circle{1.0f};
        circle.setPointCount(32);
        circle.setOrigin({1.0f, 1.0f});
        sf::CircleShape boundary{500.0f};
        boundary.setPointCount(256);
        boundary.setFillColor(sf::Color::Black);
        window.draw(boundary);
        const auto& objects = solver.getObjects();
        for (const auto& obj : objects) {
            circle.setPosition(obj.position);
            circle.setScale(obj.radius, obj.radius);
            circle.setFillColor(obj.color);
            window.draw(circle);
        }
        // Render performance
        sf::Text number;
        number.setFont(font);
        float ms = 1.0 * fpstimer.getElapsedTime().asMicroseconds() / 1000;
        number.setString(std::to_string(ms) + "ms, " + std::to_string(objects.size()) + " particles");
        number.setCharacterSize(24);
        number.setFillColor(sf::Color::Magenta);
        window.draw(number);
        
        window.display();
    }
    
    return 0;
}