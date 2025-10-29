#pragma once

#include <SDL3/SDL.h>
#include <string>
#include <vector>

namespace ElMotorcito {

	class Motorcito {

		private:
			//variables de sdl i imgui
			float main_scale;
			SDL_WindowFlags window_flags;
			SDL_Window* window;
			SDL_Renderer* renderer;


			//variables meves
			bool running = false;

			struct GameObject {
				std::string name;
			};

			struct Scene {
				std::string name;
				std::vector<GameObject> objects;
			};

			//functions
			std::vector<Scene> scenes;
			int selected_scene = -1;
			int selected_object = -1;
			Motorcito() {};

		public:
			static Motorcito& Instance();

			int Init();
			void Run();
			void Exit();

	};

}

