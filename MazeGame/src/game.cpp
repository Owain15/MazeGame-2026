
#include "game.h"

#include "core/renderer.h"
#include "core/events.h"
#include "core/events_dispatcher.h"
#include "core/events_keybord.h"
// will need splog if logging is wanted //#include "core/logging.h"

namespace MazeGame
{
	Game::Game()
		: m_Player({ 400.0f, 300.0f, 50.0f, 50.0f },{ 0.0f, 1.0f, 0.0f, 1.0f })
	{
		m_Maze.emplace_back(
			SeraphimEngine::Rect{ 300.0f, 100.0f, 400.0f, 5.0f },
			SeraphimEngine::Color{ 1.0f, 0.0f, 0.0f, 1.0f });
		m_Maze.emplace_back(
			SeraphimEngine::Rect{ 300.0f, 400.0f, 400.0f, 5.0f },
			SeraphimEngine::Color{ 1.0f, 0.0f, 0.0f, 1.0f });
		m_Maze.emplace_back(
			SeraphimEngine::Rect{ 300.0f, 100.0f, 5.0f, 300.0f },
			SeraphimEngine::Color{ 1.0f, 0.0f, 0.0f, 1.0f });
		m_Maze.emplace_back(
			SeraphimEngine::Rect{ 700.0f, 100.0f, 5.0f, 300.0f },
			SeraphimEngine::Color{ 1.0f, 0.0f, 0.0f, 1.0f });
	}

	Game::~Game()
	{}


	void Game::OnUpdate(float deltaTime)
	{
		float moveUnit = 100;
		auto nextPlayerBounds = m_Player.GetRect();


		if (m_Inputs.Up)
		{
			auto proposedPlayerBounds = nextPlayerBounds;
			float move = moveUnit * deltaTime;
			proposedPlayerBounds.y -= move;
			if (Game::CanMoveTo(proposedPlayerBounds))
			{
				nextPlayerBounds.y -= move;
			}
		}

		if (m_Inputs.Down)
		{
			auto proposedPlayerBounds = nextPlayerBounds;
			float move = moveUnit * deltaTime;
			proposedPlayerBounds.y += move;
			if (Game::CanMoveTo(proposedPlayerBounds))
			{
				nextPlayerBounds.y += move;
			}
		}

		if (m_Inputs.Left)
		{
			auto proposedPlayerBounds = nextPlayerBounds;
			float move = moveUnit * deltaTime;
			proposedPlayerBounds.x -= move;
			if (Game::CanMoveTo(proposedPlayerBounds))
			{
				nextPlayerBounds.x -= move;
			}
		}

		if (m_Inputs.Right)
		{
			auto proposedPlayerBounds = nextPlayerBounds;
			float move = moveUnit * deltaTime;
			proposedPlayerBounds.x += move;
			if (Game::CanMoveTo(proposedPlayerBounds))
			{
				nextPlayerBounds.x += move;
			}
		}



		m_Player.SetPosition(nextPlayerBounds.x, nextPlayerBounds.y);
	}

	void Game::OnRender(SeraphimEngine::Renderer& renderer)
	{
		renderer.DrawObject(m_Player);

		// DrawMaze
		for (auto& wall : m_Maze)
		{
			renderer.DrawObject(wall);
		}
		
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

namespace MazeGame
{
	bool Game::CanMoveTo(const SeraphimEngine::Rect& proposedBounds) const
	{
		const auto playerBounds = m_Player.GetCollisionBounds(proposedBounds);

		for (const auto& wall : m_Maze)
		{
			if (SeraphimEngine::Collider::Intersects(playerBounds, wall.GetCollisionBounds()))
			{
				// collition detected, move is invalid
				return false;
			}
				
		}

		// all walls tested move is valid 
		return true;

	}
}

