
#include "layerStack.h"

#include <algorithm>

namespace SeraphimEngine
{
	void LayerStack::PushLayer(std::unique_ptr<SeraphimEngine::Layer> layer)
	{
		m_Layers.emplace(m_Layers.begin() + m_LayerInsertIndex, std::move(layer));
		m_LayerInsertIndex++;
	}



	void LayerStack::PopLayer(SeraphimEngine::Layer* layer)
	{
		auto it = std::find_if(m_Layers.begin(), m_Layers.begin() + m_LayerInsertIndex,
			[layer](const std::unique_ptr<SeraphimEngine::Layer>& l) { return l.get() == layer; });
		if (it != m_Layers.begin() + m_LayerInsertIndex)
		{
			m_Layers.erase(it);
			m_LayerInsertIndex--;
		}
	}


	void LayerStack::PushOverlay(std::unique_ptr<SeraphimEngine::Layer> overlay)
	{
		m_Layers.emplace_back(std::move(overlay));
	}
	
	void LayerStack::PopOverlay(SeraphimEngine::Layer* overlay)
	{
		auto it = std::find_if(m_Layers.begin() + m_LayerInsertIndex, m_Layers.end(),
			[overlay](const std::unique_ptr<SeraphimEngine::Layer>& l) { return l.get() == overlay; });
		if (it != m_Layers.end())
		{
			m_Layers.erase(it);
		}
	}

}
