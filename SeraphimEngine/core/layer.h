
#pragma once

#include "layer_context.h"

namespace SeraphimEngine
{
	namespace Events { class Event; }
	class Renderer;

	class Layer
	{
		public:
			virtual ~Layer() = default;
			virtual void OnAttach(SeraphimEngine::LayerContext& Context) {}
			virtual void OnDetach() {}
			virtual void OnUpdate(float deltaTime) {}
			virtual void OnRender(SeraphimEngine::Renderer& renderer) {}
			virtual void OnEvent(SeraphimEngine::Events::Event& event) {}
	};


}

