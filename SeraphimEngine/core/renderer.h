
#pragma once

#include "renderer_structs.h"
#include "object2D.h"

namespace SeraphimEngine
{

	class Renderer
	{
		public:

			virtual ~Renderer() = default;
			
			virtual void BeginFrame(Color clearColor, const Camera2D& camera) = 0;
			virtual void EndFrame() = 0;
			
			//virtual void DrawRect(Rect2D rect, Color color) = 0;
			// 
			virtual void DrawObject2D(const SeraphimEngine::Object2D& object) = 0;
			
			void Draw(const SeraphimEngine::Object2D& object)
			{

				DrawObject2D(object);

				//switch (object.GetType())
				//{
				//	case Object2D: { DrawObject2D(object); break; }
				//	default: { SeraphimEngine::Log Error; }
				//}

			}


		
	protected:

			SeraphimEngine::Camera2D m_Camera;

		private:
		
	};

} // namespace SeraphimEngine