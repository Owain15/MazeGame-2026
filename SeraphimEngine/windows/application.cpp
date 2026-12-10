
#include "application.h"	


#include "logging.h"
#include "core/events_dispatcher.h"
#include "core/events_window.h"
#include "core/events_keybord.h"

#include <thread>
#include <chrono>
#include <utility>


// Applicatio Public Functions

namespace SeraphimEngine::Windows
{
	Application::Application()
		: m_Window(L"MazeGame", 1280, 720),
		m_Renderer(m_Window.GetHandle()),
		m_Camera(SeraphimEngine::Camera2D()),
		m_Running(true),
		m_Paused(false),
		m_Minimized(false)
	{
		Logging::Init();
		Seraphim_Log_CORE_INFO("Logging Initialized Subsystem Successfully.");

		m_Window.SetEventCallback([this](SeraphimEngine::Events::Event& event)
			{	OnEvent(event);});

	}

	Application::~Application()
	{
	}

	void Application::Run()
	{
		using Clock = std::chrono::steady_clock;
		auto previousFrame = Clock::now();
		constexpr auto targetFrameTime = std::chrono::duration<double>(1.0 / 60.0);

		while (m_Running)
		{
			// cache time for start of game loop cycle 
			const auto frameStart = Clock::now();
			const float deltaTime = std::chrono::duration<float>(frameStart - previousFrame).count();
			previousFrame = frameStart; // Advance even while paused/minimized.

			if (!m_Window.ProcessMessages() || !m_Running)
			{
				break;
			}


			if (!m_Paused && !m_Minimized)
			{
				UpdateGameState(deltaTime);

				Render();
			}

			//calculte fame time, delay next cylecel if needed
			const auto workTime = Clock::now() - frameStart;
			if (workTime < targetFrameTime)
				std::this_thread::sleep_for(targetFrameTime - workTime);
		}
	}

	void Application::PushLayer(std::unique_ptr<SeraphimEngine::Layer> layer)
	{ 
		const auto size = m_Window.GetWindowResizeEvent();
		
		SeraphimEngine::LayerContext context{ m_Camera,{ static_cast<float>(size.GetWidth()), static_cast<float>(size.GetHeight()) }};

		layer->OnAttach(context);

		m_LayerStack.PushLayer(std::move(layer)); 
	}

	//void Application::PopLayer(SeraphimEngine::Layer* layer)
	//{ m_LayerStack.PopLayer(layer); }

	void Application::PushOverlay(std::unique_ptr<SeraphimEngine::Layer> overlay)
	{ m_LayerStack.PushOverlay(std::move(overlay)); }

	//void Application::PopOverlay(SeraphimEngine::Layer* overlay)
	//{ m_LayerStack.PopOverlay(std::move(overlay)); }

}



// Applicatio Private Functions

namespace SeraphimEngine::Windows
{


	void Application::OnEvent(SeraphimEngine::Events::Event& event)
	{
		SeraphimEngine::Events::EventDispatcher dispatcher(event);

		dispatcher.Dispatch<SeraphimEngine::Events::Window::Resize>(
			[this](SeraphimEngine::Events::Window::Resize& resize)
			{

				if (m_Minimized)
				{
					m_Minimized = false;
					Seraphim_Log_CORE_INFO("Window restored - game loop updating {}", (m_Paused) ? "still paused" : "resumed");
				}
				
				Seraphim_Log_CORE_INFO(
					"Window resized to {}x{}",
					resize.GetWidth(),
					resize.GetHeight());
				return false;
			});

		dispatcher.Dispatch<SeraphimEngine::Events::Window::Close>(
			[this](SeraphimEngine::Events::Window::Close& close)
			{
				Seraphim_Log_CORE_INFO(close.GetName());
				m_Running = false;
				return true;
			});

		dispatcher.Dispatch<SeraphimEngine::Events::Window::Minimized>(
			[this](auto& minimized)
			{
				Seraphim_Log_CORE_INFO("{} - pausing game loop update.", minimized.GetName());
				m_Minimized = true;
				return true;
			});

		for (auto& layer : m_LayerStack)
		{
			layer->OnEvent(event);

			if(event.Handled)
			{ break; }

		}

	}

	void Application::UpdateGameState(const float deltaTime)
	{
		for (auto& layer : m_LayerStack)
		{
			layer->OnUpdate(deltaTime);
		}
	
	}

	void Application::Render()
	{
		m_Renderer.BeginFrame({ 0.1f, 0.1f, 0.1f, 1.0f }, m_Camera);
		
		for (auto& layer : m_LayerStack)
		{
			layer->OnRender(m_Renderer);
		}
		
		m_Renderer.EndFrame();
	}


}