#include <GL/glew.h>
#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include <cmath>

// Kody shaderów (zmienione na vec3 position, aby obsłużyć współrzędną Z)
const GLchar* vertexSource = R"glsl(
#version 150 core
in vec3 position;
in vec3 color;
out vec3 Color;
void main() {
    Color = color;
    gl_Position = vec4(position, 1.0);
}
)glsl";

const GLchar* fragmentSource = R"glsl(
#version 150 core
in vec3 Color;
out vec4 outColor;
void main() {
    outColor = vec4(Color, 1.0);
}
)glsl";

// Funkcja pomocnicza do sprawdzania błędów kompilacji
void checkShaderErrors(GLuint shader, std::string type) {
    GLint status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (status == GL_TRUE) {
        std::cout << "Compilation " << type << " OK" << std::endl;
    }
    else {
        char buffer[512];
        glGetShaderInfoLog(shader, 512, NULL, buffer);
        std::cout << "Compilation " << type << " ERROR\n" << buffer << std::endl;
    }
}

int main() {
    sf::ContextSettings settings;
    settings.depthBits = 24;
    sf::Window window(sf::VideoMode(800, 600), "OpenGL Wielokaty", sf::Style::Titlebar | sf::Style::Close, settings);

    glewExperimental = GL_TRUE;
    glewInit();

    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    // Kompilacja i sprawdzanie shaderów
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, NULL);
    glCompileShader(vertexShader);
    checkShaderErrors(vertexShader, "vertexShader");

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
    glCompileShader(fragmentShader);
    checkShaderErrors(fragmentShader, "fragmentShader");

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);

    // Parametry początkowe
    int punkty = 3;
    int mouse_y = 300;
    GLenum prymityw = GL_TRIANGLE_FAN;

    // Pętla główna
    bool running = true;
    while (running) {
        sf::Event windowEvent;
        bool updateVertices = false;

        while (window.pollEvent(windowEvent)) {
            if (windowEvent.type == sf::Event::Closed) running = false;

            // Zmiana liczby wierzchołków ruchem myszy (Y)
            if (windowEvent.type == sf::Event::MouseMoved) {
                if (windowEvent.mouseMove.y > mouse_y) {
                    punkty++;
                    updateVertices = true;
                }
                else if (windowEvent.mouseMove.y < mouse_y && punkty > 3) {
                    punkty--;
                    updateVertices = true;
                }
                mouse_y = windowEvent.mouseMove.y;
            }

            // Zmiana prymitywów klawiszami 1-0
            if (windowEvent.type == sf::Event::KeyPressed) {
                updateVertices = true; // Odśwież widok
                switch (windowEvent.key.code) {
                case sf::Keyboard::Num1: prymityw = GL_POINTS; break;
                case sf::Keyboard::Num2: prymityw = GL_LINES; break;
                case sf::Keyboard::Num3: prymityw = GL_LINE_STRIP; break;
                case sf::Keyboard::Num4: prymityw = GL_LINE_LOOP; break;
                case sf::Keyboard::Num5: prymityw = GL_TRIANGLES; break;
                case sf::Keyboard::Num6: prymityw = GL_TRIANGLE_STRIP; break;
                case sf::Keyboard::Num7: prymityw = GL_TRIANGLE_FAN; break;
                case sf::Keyboard::Num8: prymityw = GL_QUADS; break;
                case sf::Keyboard::Num9: prymityw = GL_QUAD_STRIP; break;
                case sf::Keyboard::Num0: prymityw = GL_POLYGON; break;
                case sf::Keyboard::Escape: running = false; break;
                default: break;
                }
            }
        }

        // Generowanie nowych wierzchołków
        std::vector<GLfloat> vertices;
        float radius = 0.5f;
        for (int i = 0; i < punkty; i++) {
            float angle = 2.0f * 3.14159f * i / punkty;
            // Pozycja X, Y, Z
            vertices.push_back(radius * cos(angle));
            vertices.push_back(radius * sin(angle));
            vertices.push_back(0.0f);
            // Kolor R, G, B (wyliczany dynamicznie)
            vertices.push_back((float)i / punkty);
            vertices.push_back(1.0f - (float)i / punkty);
            vertices.push_back(0.5f);
        }

        // Przesłanie danych do VBO
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(GLfloat), vertices.data(), GL_DYNAMIC_DRAW);

        // Atrybuty (muszą być zaktualizowane pod vec3 position)
        GLint posAttrib = glGetAttribLocation(shaderProgram, "position");
        glEnableVertexAttribArray(posAttrib);
        glVertexAttribPointer(posAttrib, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), 0);

        GLint colAttrib = glGetAttribLocation(shaderProgram, "color");
        glEnableVertexAttribArray(colAttrib);
        glVertexAttribPointer(colAttrib, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glDrawArrays(prymityw, 0, punkty);

        window.display();
    }

    glDeleteProgram(shaderProgram);
    glDeleteShader(fragmentShader);
    glDeleteShader(vertexShader);
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    window.close();

    return 0;
}