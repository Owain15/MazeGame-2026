
#include "src/componentes.h"

#include "src/game.h"
#include "windows/application.h"

#include <memory>

int main()
{

	SeraphimEngine::Windows::Application app;

	app.PushLayer(std::make_unique<MazeGame::Game>());
	//app.PushOverlay(std::make_unique<HudLayer>());

	app.Run();


    return 0;

}

