
#include "game.h"

#include "core/renderer.h"
#include "core/events.h"
#include "core/events_dispatcher.h"
#include "core/events_keybord.h"
// will need splog if logging is wanted //#include "core/logging.h"

namespace MazeGame
{
	Game::Game()
	{
		m_Player =	MazeGame::Player(
			{ 100.0f, 200.0f, 50.0f, 50.0f },
			{ 0.0f, 1.0f, 0.0f, 1.0f },
			0.0f);

		m_Wall = MazeGame::Wall(
			{ 300.0f, 400.0f, 400.0f, 5.0f },
			{ 1.0f, .0f, 0.0f, 1.0f },
			0.0f);
	}

	Game::~Game()
	{
	}


	void Game::OnUpdate(float deltaTime)
	{
		float moveUnit = 100;

		if (m_Inputs.Up)
		{
			const SeraphimEngine::Rect& player = m_Player.GetRect();
			float move = moveUnit * deltaTime;
			m_Player.SetPosition(player.x, player.y - move);
		}

		if (m_Inputs.Down)
		{
			const SeraphimEngine::Rect& player = m_Player.GetRect();
			float move = moveUnit * deltaTime;
			m_Player.SetPosition(player.x, player.y + move);
		}

		if (m_Inputs.Left)
		{
			const SeraphimEngine::Rect& player = m_Player.GetRect();
			float move = moveUnit * deltaTime;
			m_Player.SetPosition(player.x - move, player.y);
		}

		if (m_Inputs.Right)
		{
			const SeraphimEngine::Rect& player = m_Player.GetRect();
			float move = moveUnit * deltaTime;
			m_Player.SetPosition(player.x + move, player.y);
		}
	}

	void Game::OnRender(SeraphimEngine::Renderer& renderer)
	{
		renderer.DrawObject(m_Player);
		renderer.DrawObject(m_Wall);
	}
	
	void Game::OnEvent(SeraphimEngine::Events::Event& event)
	{
		SeraphimEngine::Events::EventDispatcher dispatcher(event);

		dispatcher.Dispatch<SeraphimEngine::Events::Keyboard::KeyPressed>(
			[this](SeraphimEngine::Events::Keyboard::KeyPressed& keyPressed)
			{
				//Seraphim_Log_CORE_INFO(
				//	"{} - keycode: {}",
				//	keyPressed.GetName(),
				//	keyPressed.GetKeycode());

				switch (keyPressed.GetKeycode())
				{
					// Up arrow
				case 38:
				{ m_Inputs.Up = true; break; }
				// Down arrow
				case 40:
				{ m_Inputs.Down = true; break; }
				// Left arrow
				case 37:
				{ m_Inputs.Left = true; break; }
				// Right arrow
				case 39:
				{ m_Inputs.Right = true; break; }

				}

				return false;
			});

		dispatcher.Dispatch<SeraphimEngine::Events::Keyboard::KeyReleased>(
			[this](SeraphimEngine::Events::Keyboard::KeyReleased& keyReleased)
			{
				//Seraphim_Log_CORE_INFO(
				//	"{} - keycode: {}",
				//	keyReleased.GetName(),
				//	keyReleased.GetKeycode());


				switch (keyReleased.GetKeycode())
				{
					// Up arrow
				case 38:
				{ m_Inputs.Up = false; break; }
				// Down arrow
				case 40:
				{ m_Inputs.Down = false; break; }
				// Left arrow
				case 37:
				{ m_Inputs.Left = false; break; }
				// Right arrow
				case 39:
				{ m_Inputs.Right = false; break; }
				}

				return false;
			});
	}

}