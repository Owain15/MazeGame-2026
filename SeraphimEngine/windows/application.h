
#include "window.h"
#include "renderer.h"

#include "core/object2D.h"

#include "core/layer.h"
#include "core/layerStack.h"

#include <memory>

//#include "logging.h"
//#include "core/events_dispatcher.h"
//#include "core/events_window.h"

namespace SeraphimEngine::Windows
{
	class Application
	{
		public:
			
			Application();
			~Application();
		
			void Run();

			void PushLayer(std::unique_ptr<SeraphimEngine::Layer> layer);
			//void PopLayer(SeraphimEngine::Layer* layer);
		
			void PushOverlay(std::unique_ptr<SeraphimEngine::Layer> overlay);
			//void PopOverlay(SeraphimEngine::Layer* overlay);

		private:

			void OnEvent(SeraphimEngine::Events::Event& event);

			void UpdateGameState(const float deltaTime);
			void Render();



		private:
			
			SeraphimEngine::Windows::Window m_Window;
			
			SeraphimEngine::Windows::Renderer m_Renderer;
			SeraphimEngine::Camera2D m_Camera;

			SeraphimEngine::LayerStack m_LayerStack;

			bool m_Running;
			bool m_Paused;
			bool m_Minimized;

	
	};
}