
#include "level_01.h"

#include "core/renderer.h"
#include "core/events.h"
#include "core/events_dispatcher.h"
#include "core/events_keybord.h"
// will need splog if logging is wanted //#include "core/logging.h"

namespace MazeGame
{

	constexpr float kineticFrictionDeceleration = 10.0f;
	constexpr float rotationFrictionDeceleration = 0.1f;

	Level_01::Level_01()
		: m_Player  ({ 50.0f, 550.0f}, 50.0f, 50.0f),
		  m_Endpoint({250.0f, 350.0f}, 50.0f, 50.0f),
		  m_Maze(BuildMaze())
	    {}

	Level_01::~Level_01()
	{}

	void Level_01::OnAttach(SeraphimEngine::LayerContext& Context)
	{
	
		float mazeWidth  = Context.Viewport.Width;
		float mazeHeight = Context.Viewport.Height;

		float mazeLeft   = - 200.0f;
		float mazeTop    = -  25.0f;

		//initalise level camera
		const float zoom = std::min(Context.Viewport.Width  / mazeWidth,
			                        Context.Viewport.Height / mazeHeight);

		Context.Camera.zoom = zoom;
		Context.Camera.x = mazeLeft + mazeWidth / 2.0f - Context.Viewport.Width  / (2.0f * zoom);
		Context.Camera.y = mazeTop + mazeHeight / 2.0f - Context.Viewport.Height / (2.0f * zoom);
	
	}

	void Level_01::OnUpdate(float deltaTime)
	{

		// Update player rotation based on left & right inputs
		float deltaRotation = 0.0f;
		float rotateUnit = 0.2f; // radians per second
		
		if(m_Inputs.Left && !m_Inputs.Right)
		{ deltaRotation += - (rotateUnit * deltaTime); }
		else
		if(m_Inputs.Right && !m_Inputs.Left)
		{ deltaRotation += ( rotateUnit * deltaTime); }


		// Update player position based on up & downinputs
		const float moveUnit = 20.0f;  // pixels per second
		float deltaMove = 0.0f;

		if (m_Inputs.Up && !m_Inputs.Down)
		{  deltaMove =  (moveUnit * deltaTime); }
		else
		if (m_Inputs.Down && !m_Inputs.Up)
		{ deltaMove = - (moveUnit * deltaTime); }
		
		const auto frictionDeltaVelocity = kineticFrictionDeceleration * deltaTime;
		const auto frictionDeltaRotation = rotationFrictionDeceleration * deltaTime;
		
		m_Player.Update(deltaRotation, deltaMove, frictionDeltaVelocity, frictionDeltaRotation);
			

		
		//// Check if playerMove is valid, if so update player position
		//if(Level_01::CanMoveTo(playerMove))
		//{ 
		//	m_Player.SetPosition(playerMove.GetPosition());
		//	m_Player.SetRotationRadians(playerMove.GetRotationRadians());
		//}

	}

	void	Level_01::OnRender(SeraphimEngine::Renderer& renderer)
	{
		
		// Draw Maze
		for (auto& wall : m_Maze)
		{
			renderer.DrawObject2D(wall);
		}

		// Draw Endpoint
		renderer.DrawObject2D(m_Endpoint);

		// Draw Player
		renderer.DrawObject2D(m_Player);
	}
	
	void Level_01::OnEvent(SeraphimEngine::Events::Event& event)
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

	std::vector<MazeGame::Wall> Level_01::BuildMaze()
	{
		std::vector<MazeGame::Wall> maze;

		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{   0.0f,0.0f   }, SeraphimEngine::Geometery2D::Point{ 800.0f,0.0f   }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 800.0f,0.0f   }, SeraphimEngine::Geometery2D::Point{ 800.0f,600.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 800.0f,600.0f }, SeraphimEngine::Geometery2D::Point{   0.0f,600.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{   0.0f,  0.0f }, SeraphimEngine::Geometery2D::Point{   0.0f,600.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		//maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{   0.0f,500.0f }, SeraphimEngine::Geometery2D::Point{ 300.0f,500.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));

		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 400.0f,600.0f }, SeraphimEngine::Geometery2D::Point{ 400.0f,400.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 200.0f,300.0f }, SeraphimEngine::Geometery2D::Point{ 700.0f,300.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 300.0f,502.0f }, SeraphimEngine::Geometery2D::Point{ 300.0f,298.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 200.0f,402.0f }, SeraphimEngine::Geometery2D::Point{ 200.0f,298.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 500.0f,402.0f }, SeraphimEngine::Geometery2D::Point{ 500.0f,298.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 500.0f,500.0f }, SeraphimEngine::Geometery2D::Point{ 700.0f,500.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 700.0f,502.0f }, SeraphimEngine::Geometery2D::Point{ 700.0f,398.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 600.0f,502.0f }, SeraphimEngine::Geometery2D::Point{ 600.0f,398.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 700.0f,400.0f }, SeraphimEngine::Geometery2D::Point{ 600.0f,400.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{   0.0f,300.0f }, SeraphimEngine::Geometery2D::Point{ 100.0f,300.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 100.0f,298.0f }, SeraphimEngine::Geometery2D::Point{ 100.0f,402.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 100.0f,202.0f }, SeraphimEngine::Geometery2D::Point{ 100.0f, 98.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 100.0f,100.0f }, SeraphimEngine::Geometery2D::Point{ 200.0f,100.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 200.0f, 98.0f }, SeraphimEngine::Geometery2D::Point{ 200.0f,202.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 300.0f,200.0f }, SeraphimEngine::Geometery2D::Point{ 600.0f,200.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 300.0f, 98.0f }, SeraphimEngine::Geometery2D::Point{ 300.0f,  0.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 600.0f, 98.0f }, SeraphimEngine::Geometery2D::Point{ 600.0f,202.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 700.0f,100.0f }, SeraphimEngine::Geometery2D::Point{ 800.0f,100.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 700.0f,302.0f }, SeraphimEngine::Geometery2D::Point{ 700.0f,198.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 500.0f,102.0f }, SeraphimEngine::Geometery2D::Point{ 500.0f,  0.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 600.0f, 98.0f }, SeraphimEngine::Geometery2D::Point{ 600.0f,202.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));
		maze.emplace_back(MazeGame::Wall(SeraphimEngine::Geometery2D::Point{ 400.0f,100.0f }, SeraphimEngine::Geometery2D::Point{ 500.0f,100.0f }, 5.0f, SeraphimEngine::Color{ 0.5f, 0.5f, 0.5f, 1.0f }));



		return maze;
	}

	bool Level_01::CanMoveTo(const SeraphimEngine::Object2D& object) const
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

