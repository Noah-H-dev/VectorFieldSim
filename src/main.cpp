#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <vector>
#include <cmath>

#include "shaders/shader.h"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"
#define GLFW_INITIALIZE glfwInit();  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#define GLAD_INITIALIZE GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "VectorFields", nullptr, nullptr);if (window == nullptr){std::cout << "Failed to create GLFW window" << std::endl;glfwTerminate();return -1;}glfwMakeContextCurrent(window);glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))){std::cout << "Failed to initialize GLAD" << std::endl;return -1;}
#ifdef __APPLE__
glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif


void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);



// settings
constexpr unsigned int SCR_WIDTH = 800;
constexpr unsigned int SCR_HEIGHT = 600;
constexpr double pi = 3.1415926535897932384626433832795;
float xBound = 0.5;
float yBound = 0.5;
float markInterval = 0.1;
float precision = 0.05;


double x_equation(double x, double y) {
    return y;
}
double y_equation(double x, double y) {
    return x*x;
}

struct vecArrow {
    unsigned int VAO, VBO;
    unsigned int pointVAO, pointVBO;
    bool drawArrow;
    float vertices[6] = {
        // x,   y,   z
        0.f, 0.f, 0.0f,
        0.1f,  0.0f, 0.0f,   // first segment
    };
    float point[9] = {
        -0.5f, -0.5f, 0.0f,
        -0.5f, 0.5f, 0.0f,
        0.5f, 0.0f, 0.0f
    };
    Shader* vecShader;

    vecArrow(Shader &shader, bool arrow) {
        drawArrow = arrow;
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

        // location 0 matches vertex shader `layout(location = 0) in vec3 aPos;`
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glBindVertexArray(0);

        glGenVertexArrays(1, &pointVAO);
        glGenBuffers(1, &pointVBO);

        glBindVertexArray(pointVAO);

        glBindBuffer(GL_ARRAY_BUFFER, pointVBO);
        glBufferData(GL_ARRAY_BUFFER, sizeof(point), point, GL_STATIC_DRAW);

        // location 0 matches vertex shader `layout(location = 0) in vec3 aPos;`
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
        glBindVertexArray(0);

        vecShader = &shader;
    }
    ~vecArrow() {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteVertexArrays(1, &pointVAO);
        glDeleteBuffers(1, &pointVBO);
    }
    void draw(double mag, double rad, double xPos, double yPos) {
        vecShader->use();
        glm::mat4 projection = glm::ortho(-xBound, xBound, -yBound, yBound, -1.0f, 1.0f);
        auto model = glm::mat4(1.0f);
        model = glm::translate(model, glm::vec3(xPos, yPos, 0.0f));
        model = glm::rotate(model,(float) rad, glm::vec3(0.0f, 0.0f, 1.0f));
        model = glm::scale(model, glm::vec3(mag, 1.0f, 1.0f));


        vecShader->setMat4("projection", projection);
        vecShader->setMat4("model", model);

        glBindVertexArray(VAO);
        glDrawArrays(GL_LINES, 0, 2);
        glBindVertexArray(0);
        if (drawArrow) {
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(xPos, yPos, 0.0f));           // Position at arrow origin
            model = glm::rotate(model, (float)rad, glm::vec3(0.0f, 0.0f, 1.0f)); // Rotate to match arrow
            model = glm::translate(model, glm::vec3(mag * 0.1f, 0.0f, 0.0f));    // Move to arrow tip
            model = glm::scale(model, glm::vec3(0.01f * xBound/0.5f, 0.01f * xBound/0.5f, 1.0f));  // Scale arrowhead
            vecShader->setMat4("model", model);
            glBindVertexArray(pointVAO);
            glDrawArrays(GL_TRIANGLES, 0, 3);
            glBindVertexArray(0);
        }
    }
};



std::vector<double> pointData(double x, double y) {
    std::vector<double> data;
    double xDat = x_equation(x, y);
    double yDat = y_equation(x, y);

    // Calculate angle using atan2 (handles all quadrants correctly)
    double angle = atan2(yDat, xDat);

    // Calculate magnitude
    double magnitude = sqrt(xDat * xDat + yDat * yDat);

    data.push_back(angle);
    data.push_back(magnitude);
    return data;
}

void drawVectorField(vecArrow &vec) {
    for (double i = 0; i <= yBound; i+=precision) {
        for (double j = 0; j <= xBound; j+=precision) {
            std::vector<double> data1 = pointData(i, j);
            std::vector<double> data2 = pointData(-i, j);
            std::vector<double> data3 = pointData(i, -j);
            std::vector<double> data4 = pointData(-i, -j);

            vec.draw(data1[1], data1[0], i, j);
            vec.draw(data2[1], data2[0], -i, j);
            vec.draw(data3[1], data3[0], i, -j);
            vec.draw(data4[1], data4[0], -i, -j);
        }
    }
}
void drawAxis(vecArrow &X, vecArrow &Y,vecArrow &hashMarks) {
    float markSizeX = 0.2;
    float markSizeY = 0.2;
    X.draw(2*10*xBound,0,-xBound,0);
    for (double i = 0; i <= xBound; i+=markInterval) {
        hashMarks.draw(markSizeX*2,pi/2.0f,i, -markSizeX/10.0f);
        hashMarks.draw(markSizeX*2,pi/2.0f,-i, -markSizeX/10.0f);
    }
    Y.draw(2*10*yBound,pi/2,0,-yBound);
    for (double i = 0; i <= yBound; i+=markInterval) {
        hashMarks.draw(markSizeY*2,0,-markSizeY/10.0f,i);
        hashMarks.draw(markSizeY*2,0,-markSizeY/10.0f,-i);
    }
}

int main()
{
    GLFW_INITIALIZE;
    GLAD_INITIALIZE;


    Shader shader("../src/shaders/vectors.vs","../src/shaders/vectors.fs");
    Shader axisShader("../src/shaders/coordinates.vs","../src/shaders/coordinates.fs");
    vecArrow vec(shader, true);
    vecArrow xAxis(axisShader, false);
    vecArrow yAxis(axisShader, false);
    vecArrow hashMarks(axisShader, false);


    glfwSetScrollCallback(window, scroll_callback);

    while (!glfwWindowShouldClose(window)){

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        drawVectorField(vec);
        drawAxis(xAxis, yAxis, hashMarks);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }


    glfwTerminate();
    return 0;
}


void processInput(GLFWwindow *window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void scroll_callback(GLFWwindow *window, double xoffset, double yoffset) {
    xBound += yoffset;
    xBound = (xBound < 0.5f)? 0.5f : xBound;
    yBound += yoffset;
    yBound = (yBound < 0.5f)? 0.5f : yBound;

    precision = xBound/10;

}

void framebuffer_size_callback(GLFWwindow* window, int width, int height){
    // make sure the viewport matches the new window dimensions; note that width and 
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}
