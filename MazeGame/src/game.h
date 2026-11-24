
#pragma once

#include "core/layer.h"
#include "componentes.h"

#include <vector>

namespace MazeGame 
{

    class Game : public SeraphimEngine::Layer
    {
        public:

            Game();
			~Game();

            void OnUpdate(float deltaTime) override;
            void OnRender(SeraphimEngine::Renderer& renderer) override;
            void OnEvent(SeraphimEngine::Events::Event& event) override;
  
        private:

            bool CanMoveTo(const SeraphimEngine::Rect& proposedBounds) const;

        private:

            MazeGame::Player m_Player;

            std::vector<MazeGame::Wall> m_Maze;

            struct Inputs
            {
                bool Up = false;
                bool Down = false;
                bool Left = false;
                bool Right = false;

            } m_Inputs;


    };

}