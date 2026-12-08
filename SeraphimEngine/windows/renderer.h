
#pragma once

#include "core/renderer.h"
#include "Windows.h"
#include <memory>

#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace SeraphimEngine::Windows 
{

	class Renderer final : public  SeraphimEngine::Renderer
	{
		public:

			explicit Renderer(HWND windowHandle);

			~Renderer() override;

			void BeginFrame(Color clearColor, const Camera2D& camera) override;
			void EndFrame() override;

			//void DrawRect(Rect2D rect, Color color) override;

			void DrawObject2D(const SeraphimEngine::Object2D& object) override;
			
		private:
		
			struct GraphicsState; // EGL/GLES
			std::unique_ptr<GraphicsState> m_State;

	};

} // namespace SeraphimEngine
