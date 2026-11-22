
#pragma once


namespace SeraphimEngine
{
	namespace Events { class Event; }
	class Renderer;

	class Layer
	{
		public:
			virtual ~Layer() = default;
			virtual void OnAttach() {}
			virtual void OnDetach() {}
			virtual void OnUpdate(float deltaTime) {}
			virtual void OnRender(SeraphimEngine::Renderer& renderer) {}
			virtual void OnEvent(SeraphimEngine::Events::Event& event) {}
	};


}

