#include "Motorcito.h"
#include "Vectorr.h"

#include <iostream>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <stdio.h>

using namespace ElMotorcito;

int Motorcito::Init() {
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
    {
        printf("Error: SDL_Init(): %s\n", SDL_GetError());
        return -1;
    }

    main_scale = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
    window_flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIDDEN | SDL_WINDOW_HIGH_PIXEL_DENSITY;

    window = SDL_CreateWindow("Dear ImGui SDL3+OpenGL3 example", (int)(1280 * main_scale), (int)(800 * main_scale), window_flags);
    if (window == nullptr)
    {
        printf("Error: SDL_CreateWindow(): %s\n", SDL_GetError());
        return -1;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    SDL_SetRenderVSync(renderer, 1);
    if (renderer == nullptr)
    {
        SDL_Log("Error: SDL_CreateRenderer(): %s\n", SDL_GetError());
        return 1;
    }

    SDL_SetWindowPosition(window, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    SDL_ShowWindow(window);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; 
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    style.ScaleAllSizes(main_scale);        
    style.FontScaleDpi = main_scale;        

    ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer3_Init(renderer);

    return 0;
}

void Motorcito::Run() {

    bool W_UI_PLAY = true;
    bool W_UI_SCENE = true;
    bool W_UI_OBJECTS = true;

    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;


    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    running = true;
	while (running) {

    
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            ImGui_ImplSDL3_ProcessEvent(&event);
            if (event.type == SDL_EVENT_QUIT)
                running = false;
            if (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == SDL_GetWindowID(window))
                running = false;

// [ Inputs ]

        }


        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // [ UI ]

        if (W_UI_PLAY) 
        {
            ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_Always);
            ImGui::Begin("Motorcito", nullptr,
                ImGuiWindowFlags_NoCollapse |
                ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove |
                ImGuiWindowFlags_AlwaysAutoResize
            );

            if (ImGui::Button("Play")) {

            }

            if (ImGui::Button("Stop")) {

            }

            ImGui::End();
        }

        if (W_UI_SCENE) {


            ImGui::Begin("Escenas", nullptr,
                ImGuiWindowFlags_AlwaysAutoResize);

            if (ImGui::Button("Add Escena")) {
                ImGui::OpenPopup("Nueva Escena");
            }

            if (ImGui::BeginPopupModal("Nueva Escena", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
                static char newSceneName[64] = "";

                ImGui::Text("Enter scene name:");
                ImGui::InputText("##NewSceneName", newSceneName, IM_ARRAYSIZE(newSceneName));

                if (ImGui::Button("Add")) {
                    Scene newScene;
                    newScene.name = newSceneName;
                    scenes.push_back(newScene);
                    selected_scene = (int)scenes.size() - 1;
                    strcpy_s(newSceneName, sizeof(newSceneName), "Nueva Escena");
                    ImGui::CloseCurrentPopup();
                }

                ImGui::SameLine();
                if (ImGui::Button("Cancelar")) {
                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }

            ImGui::SameLine();
            if (ImGui::Button("Eliminar Escena")) {
                if (selected_scene >= 0 && selected_scene < scenes.size()) {
                    scenes.erase(scenes.begin() + selected_scene);
                    selected_scene = -1;
                }
            }

            ImGui::Separator();
            ImGui::Text("Escenas:");
            for (int i = 0; i < scenes.size(); i++) {
                ImGui::PushID(i);

                bool isSelected = (i == selected_scene);
                if (ImGui::Selectable(scenes[i].name.c_str(), isSelected)) {
                    selected_scene = i;
                    selected_object = -1;
                }

                ImGui::PopID();
            }

            ImGui::End();
        }

        if (W_UI_OBJECTS) {
            ImGui::Begin("Objetos", nullptr,
                ImGuiWindowFlags_AlwaysAutoResize);


            if (selected_scene >= 0 && selected_scene < scenes.size()) {
                Scene& currentScene = scenes[selected_scene];

                ImGui::Text("Escena: %s", currentScene.name.c_str());
                ImGui::Separator();

                if (ImGui::Button("Add Objeto")) {
                    ImGui::OpenPopup("Nuevo Objeto");
                }

                if (ImGui::BeginPopupModal("Nuevo Objeto", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
                    static char newObjectName[64] = "";

                    ImGui::Text("Nuevo Objeto:");
                    ImGui::InputText("##newObjectName", newObjectName, IM_ARRAYSIZE(newObjectName));

                    if (ImGui::Button("Add")) {
                        GameObject newObj;
                        newObj.name = newObjectName;
                        currentScene.objects.push_back(newObj);
                        strcpy_s(newObjectName, sizeof(newObjectName), "Nuevo Objeto");
                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::SameLine();
                    if (ImGui::Button("Cancelar")) {
                        ImGui::CloseCurrentPopup();
                    }

                    ImGui::EndPopup();
                }

                ImGui::SameLine();
                if (ImGui::Button("Eliminar objeto")) {
                    if (!currentScene.objects.empty()) {
                        currentScene.objects.pop_back();
                    }
                }

                ImGui::Separator();

                ImGui::Text("Objetos en la escena:");
                for (int i = 0; i < currentScene.objects.size(); i++) {
                    ImGui::PushID(i);

                    bool isSelected = (i == selected_object);
                    if (ImGui::Selectable(currentScene.objects[i].name.c_str(), isSelected)) {
                        selected_object = i;
                    }

                    ImGui::PopID();
                }
            }
            else {
                ImGui::Text("Selecciona una escena:");
            }

            ImGui::End();
        }


        // [ Rendering ]
        ImGui::Render();
        SDL_SetRenderScale(renderer, io.DisplayFramebufferScale.x, io.DisplayFramebufferScale.y);
        SDL_SetRenderDrawColorFloat(renderer, clear_color.x, clear_color.y, clear_color.z, clear_color.w);
        SDL_RenderClear(renderer);

        // [ Objects Rendering ]


        // [ ImGui Rendering ]
        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer);
        SDL_RenderPresent(renderer);

        // [ Delay ]
        // [If using SDL_MAIN_USE_CALLBACKS: all code below would likely be your SDL_AppIterate() function]
        if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
        {
            SDL_Delay(10);
            continue;
        }
	}
}

void Motorcito::Exit() {

    ImGui_ImplSDLRenderer3_Shutdown();
    ImGui_ImplSDL3_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

Motorcito& Motorcito::Instance()
{
    static Motorcito instance;
    return instance;
}