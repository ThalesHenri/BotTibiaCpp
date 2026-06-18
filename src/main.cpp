#include <iostream>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#define WIDTH 1200
#define HEIGHT 600


int main() {
    
    if(!glfwInit()) return -1;

    // Configurando OpeGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //ponteiro
    GLFWwindow* window = glfwCreateWindow(WIDTH,HEIGHT, "Boto de Tíbia",nullptr ,nullptr);
    if (!window){
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); //V-Sync
    

    //Inicializando o ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark(); //Tema Escuro

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330"); //Inicializa de fato o OpenGL


    //Loop de Renderizaçao
    while(!glfwWindowShouldClose(window)){
        glfwPollEvents(); //"Leitor" de eventos
        
        //Novo Frame
        //No C++, trabalhando com OpenGl,GLFW(Framework) e o ImGui Temos que abrir o frame nos 3 
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        //Frame Inicializado no topo esquerdo (0,0)
        ImGui::SetNextWindowPos(ImVec2(0,0));//ImVec2 é um vetor usado pra guardar posição, semelhante a uma tupla
        
        //Colocamos o Tamanho do frame ImGui para ser igual ao tamanho da janela do OpenGL
        //Lista de flags para personalizar o frame e ter somente as decoraçoes do OpenGL
        ImGuiWindowFlags window_flags = 0;
        window_flags |= ImGuiWindowFlags_NoTitleBar;
        window_flags |= ImGuiWindowFlags_NoResize;
        window_flags |= ImGuiWindowFlags_NoMove;
        window_flags |= ImGuiWindowFlags_NoCollapse;   
        window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus;


        //Precisa criar uma janela interna dentro do ImGui, chamando a interface
        ImGui::Begin("Painel de Controle",nullptr,window_flags);
        ImGui::Text("Olá Mundo! DEMO");
        ImGui::End();
        ImGui::Render();
        //Limpa a tela do OpenGL (Evita "rastros" de frames passados)
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Cor de fundo (cinza escuro)
        glClear(GL_COLOR_BUFFER_BIT);

        //Pega os dados do ImGui e joga na tela via OpenGL
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);


    }

    //Limpeza, pois no C++ temos que matar tudo que inicializamos
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
