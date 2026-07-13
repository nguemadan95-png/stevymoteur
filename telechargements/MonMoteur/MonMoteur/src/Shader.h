#pragma once

#include <glad/glad.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

// Charge, compile et lie un vertex shader + fragment shader en un "shader program"
// utilisable par le GPU. Usage : Shader shader("shaders/basic.vert", "shaders/basic.frag");
class Shader
{
public:
    unsigned int ID = 0;

    Shader(const std::string& vertexPath, const std::string& fragmentPath)
    {
        std::string vertexCode = readFile(vertexPath);
        std::string fragmentCode = readFile(fragmentPath);

        unsigned int vertex = compile(GL_VERTEX_SHADER, vertexCode, "VERTEX");
        unsigned int fragment = compile(GL_FRAGMENT_SHADER, fragmentCode, "FRAGMENT");

        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);
        checkLinkErrors(ID);

        // Les shaders individuels ne sont plus necessaires une fois lies au programme
        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    void use() const
    {
        glUseProgram(ID);
    }

private:
    static std::string readFile(const std::string& path)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            std::cerr << "Erreur : impossible d'ouvrir le fichier shader : " << path << "\n";
            return "";
        }
        std::stringstream stream;
        stream << file.rdbuf();
        return stream.str();
    }

    static unsigned int compile(GLenum type, const std::string& source, const char* label)
    {
        unsigned int shader = glCreateShader(type);
        const char* src = source.c_str();
        glShaderSource(shader, 1, &src, nullptr);
        glCompileShader(shader);

        int success = 0;
        char infoLog[512];
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            std::cerr << "Erreur de compilation shader (" << label << ") :\n" << infoLog << "\n";
        }
        return shader;
    }

    static void checkLinkErrors(unsigned int program)
    {
        int success = 0;
        char infoLog[512];
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(program, 512, nullptr, infoLog);
            std::cerr << "Erreur de linkage du shader program :\n" << infoLog << "\n";
        }
    }
};
