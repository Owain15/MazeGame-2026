


#include "src/game.h"
#include "src/level_01.h"

#include "src/componentes.h"

#include "windows/application.h"

#include <memory>

int main()
{

	SeraphimEngine::Windows::Application app;

	//app.PushLayer(std::make_unique<MazeGame::Game>());
	//app.PushOverlay(std::make_unique<HudLayer>());

	app.PushLayer(std::make_unique<MazeGame::Level_01>());

	app.Run();


    return 0;

}

