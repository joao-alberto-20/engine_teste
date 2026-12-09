#ifndef COMPILER_SHADER
#define COMPILER_SHADER
#include"../config/config.h"

class c_shader{
    public:
    unsigned int program;
    c_shader(const char* vertexPath, const char* fragmentPath){
        std::string vshader=c_arquivo(vertexPath);
        std::string fshader=c_arquivo(fragmentPath);
        const char* vertexShader=vshader.c_str();
        const char* fragmentShader=fshader.c_str();
        unsigned int vertex, fragment;
        //vertex
        vertex=glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &vertexShader, NULL);
        glCompileShader(vertex);
        //fragment
        fragment=glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &fragmentShader, NULL);
        glCompileShader(fragment);
        //programa
        program=glCreateProgram();
        glAttachShader(program, vertex);
        glAttachShader(program, fragment);
        glLinkProgram(program);
        //deleta os shaders
        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    void use(){
        glUseProgram(program);
    }
};
#endif