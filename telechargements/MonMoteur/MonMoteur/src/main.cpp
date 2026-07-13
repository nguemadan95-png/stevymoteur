#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <atomic>
#include "Shader.h"

// Structure simple pour stocker les objets
struct GameObject { float x, y; };

// Variables globales
std::vector<GameObject> sceneObjects; // Liste des objets
std::mutex mtx;                       // Protection pour le multithreading

void framebufferSizeCallback(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {
    // 1. Initialisation du Serveur HTTP
    httplib::Server svr;
    svr.Post("/create-cube", [&](const httplib::Request& /*req*/, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(mtx);
        sceneObjects.push_back({0.0f, 0.0f}); // Ajoute un objet à la liste
        std::cout << "Commande recue : Objet ajoute. Total : " << sceneObjects.size() << std::endl;
        res.set_content("Success", "text/plain");
    });

    std::thread serverThread([&]() {
        std::cout << "Serveur demarre sur le port 8080..." << std::endl;
        svr.listen("0.0.0.0", 8080);
    });

    // 2. Initialisation OpenGL
    if (!glfwInit()) {
        std::cerr << "Echec de l'initialisation de GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "MonMoteur", nullptr, nullptr);
    if (!window) {
        std::cerr << "Echec de la creation de la fenetre GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSwapInterval(1); // V-Sync

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Echec de l'initialisation de GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);

    Shader shader("shaders/basic.vert", "shaders/basic.frag");

    // Donnees du triangle
    float vertices[] = {
        0.0f,  0.2f, 0.0f,
       -0.2f, -0.2f, 0.0f,
        0.2f, -0.2f, 0.0f
    };

    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);

    // Recupere l'emplacement de l'uniform une seule fois (le shader doit declarer "uniform vec2 uOffset;")
    GLint offsetLoc = glGetUniformLocation(shader.ID, "uOffset");

    // 3. Boucle principale
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        glClearColor(0.10f, 0.10f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();
        glBindVertexArray(VAO);

        {
            // On copie la liste sous verrou pour minimiser le temps de lock
            std::vector<GameObject> objectsSnapshot;
            {
                std::lock_guard<std::mutex> lock(mtx);
                objectsSnapshot = sceneObjects;
            }

            for (const auto& obj : objectsSnapshot) {
                if (offsetLoc != -1) {
                    glUniform2f(offsetLoc, obj.x, obj.y);
                }
                glDrawArrays(GL_TRIANGLES, 0, 3);
            }
        }

        glBindVertexArray(0);
        glfwSwapBuffers(window);
    }

    // 4. Nettoyage
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glfwDestroyWindow(window);
    glfwTerminate();

    svr.stop();
    if (serverThread.joinable()) {
        serverThread.join();
    }

    return 0;
}