#include<iostream>
#include<glad/gl.h>
#include<SDL3/SDL.h>
#include"src/shader/compiler.h"
#include"src/mesh/render.h"

const Uint64 time_fps=60;
const Uint64 limite_fps=1000000000ULL/time_fps;
int main(int argc, char* argv[]){
    float m, g, p, t;
    m=10; g=9.8, t=0.0;
    p=m*g;
    std::cout<<"m="<<m<<"\ng="<<g<<"\np=m*g -> p="<<p<<'\n';
    if(!SDL_Init(SDL_INIT_VIDEO)){
        std::cout<<"erro de inicialzação";
        return 0;
    }
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_Window* janela=SDL_CreateWindow("janela-1",
        800,600,
        SDL_WINDOW_OPENGL);
    if(!janela){
        std::cout<<"erro de criação de janela";
        SDL_Quit();
        return 0;
    }
    SDL_GLContext glcontext=SDL_GL_CreateContext(janela);
    if(!glcontext){
        std::cout<<"erro de criação do contexto opengl";
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 0;
    }
    if(!gladLoaderLoadGL()){
        std::cout<<"erro no glad";
        SDL_GL_DestroyContext(glcontext);
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 0;
    }
    //compiler shader
    c_shader s("src/shader/vertex.shader", "src/shader/fragment.shader");
    //configira o triagulo
    render r;
    bool draw=true;
    SDL_Event event;
    while(draw){
        Uint64 frema_start=SDL_GetTicksNS();
        while(SDL_PollEvent(&event)){
            if(event.type==SDL_EVENT_QUIT){
                draw=false;
            };
            if(event.type==SDL_EVENT_MOUSE_BUTTON_DOWN){
                r.reset();
                t=0;
            }
        }
        glClearColor(0.5f, 0.5f, 0.5f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        //desenhar o triangle a cada frema
        s.use();
        r.update(0.000001f*(p*t));
        r.r_r();
        SDL_GL_SwapWindow(janela);
        if(time_fps<limite_fps){
            SDL_DelayNS(limite_fps-time_fps);
        }
        t++;
    }
    SDL_GL_DestroyContext(glcontext);
    SDL_DestroyWindow(janela);
    SDL_Quit();
}