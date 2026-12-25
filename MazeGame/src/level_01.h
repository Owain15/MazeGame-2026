
#pragma once

#include "core/collider_vec.h"
#include "core/layer.h"
#include "componentes.h"

#include <vector>

namespace MazeGame 
{

    class Level_01 : public SeraphimEngine::Layer
    {
        public:

            Level_01();
			~Level_01();

            void OnAttach(SeraphimEngine::LayerContext& Context) override;

            void OnUpdate(float deltaTime) override;
            void OnRender(SeraphimEngine::Renderer& renderer) override;
            void OnEvent(SeraphimEngine::Events::Event& event) override;
  
        private:

            std::vector<MazeGame::Wall> BuildMaze();

 
        private:

            MazeGame::Player m_Player;

			MazeGame::Endpoint m_Endpoint;

            std::vector<MazeGame::Wall> m_Maze;

			SeraphimEngine::Physics::ColliderVec m_ColliderVec;

            struct Inputs
            {
                bool Up = false;
                bool Down = false;
                bool Left = false;
                bool Right = false;

            } m_Inputs;


    };

}