
#include "game.h"

#include "core/renderer.h"
#include "core/events.h"
#include "core/events_dispatcher.h"
#include "core/events_keybord.h"
// will need splog if logging is wanted //#include "core/logging.h"

namespace MazeGame
{
	Game::Game()
		: m_Player({10.0f,10.0f}, 50.0f, 50.0f),
		  m_Maze(BuildMaze())
	    {}

	Game::~Game()
	{}


	void Game::OnUpdate(float deltaTime)
	{

		//// Create copy of player to pdate based on inputs
		//SeraphimEngine::Object2D playerMove = m_Player;


		//// Update player position based on up & downinputs
		//float moveUnit = 100.0f; // pixels per second
		//if (m_Inputs.Up)
		//{ playerMove.IncrementPosition(playerMove.CalculateVector(  (moveUnit * deltaTime))); }

		//if (m_Inputs.Down)
		//{ playerMove.IncrementPosition(playerMove.CalculateVector( -(moveUnit * deltaTime))); }



		//// Update player rotation based on left & right inputs
		//float rotateUnit = 1.0f; // radians per second

		//if (m_Inputs.Left)
		//{ playerMove.IncrementRotationRadians( - (rotateUnit * deltaTime)); }

		//if (m_Inputs.Right)
		//{ playerMove.IncrementRotationRadians( rotateUnit * deltaTime); }

		//
		//// Check if playerMove is valid, if so update player position
		//if(Game::CanMoveTo(playerMove))
		//{ 
		//	m_Player.SetPosition(playerMove.GetPosition());
		//	m_Player.SetRotationRadians(playerMove.GetRotationRadians());
		//}

	}

	void Game::OnRender(SeraphimEngine::Renderer& renderer)
	{
		//deaw Player
		renderer.DrawObject2D(m_Player);

		// DrawMaze
		for (auto& wall : m_Maze)
		{
			renderer.DrawObject2D(wall);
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

	std::vector<MazeGame::Wall> Game::BuildMaze()
	{
		std::vector<MazeGame::Wall> maze;

		maze.emplace_back(MazeGame::Wall(
			SeraphimEngine::Geometery2D::Point{ 100.0f,100.0f },
			SeraphimEngine::Geometery2D::Point{ 400.0f,300.0f },
			5.0f,
			SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));

		maze.emplace_back(MazeGame::Wall(
			SeraphimEngine::Geometery2D::Point{ 400.0f,300.0f },
			SeraphimEngine::Geometery2D::Point{ 800.0f,300.0f },
			5.0f,
			SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));


		return maze;
	}

	bool Game::CanMoveTo(const SeraphimEngine::Object2D& object) const
	{
		
		for (const auto& wall : m_Maze)
		{
			if (SeraphimEngine::Collider::Intersects(object, wall))
			{
				// collition detected, move is invalid
				return false;
			}
				
		}

		// all walls tested move is valid 
		return true;

	}
}

