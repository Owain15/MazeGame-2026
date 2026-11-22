
#pragma once

#include "layer.h"

#include <vector>
#include <memory>

namespace SeraphimEngine
{
	
	namespace Events { class Event; }

	class LayerStack
	{
		public:

			LayerStack() = default;
			~LayerStack() = default;
		
			std::vector<std::unique_ptr<SeraphimEngine::Layer>>::iterator begin() { return m_Layers.begin(); }
			std::vector<std::unique_ptr<SeraphimEngine::Layer>>::iterator end() { return m_Layers.end(); }

			void PushLayer(std::unique_ptr<SeraphimEngine::Layer> layer);
			void PopLayer(SeraphimEngine::Layer* layer);
		
			void PushOverlay(std::unique_ptr<SeraphimEngine::Layer> overlay);
			void PopOverlay(SeraphimEngine::Layer* overlay);

		private:
		
			std::vector<std::unique_ptr<SeraphimEngine::Layer>> m_Layers;
			unsigned int m_LayerInsertIndex = 0;
	};


}

