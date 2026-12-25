

#include "src/level_01.h"

#include "src/componentes.h"

#include "windows/application.h"

#include <memory>

int main()
{

	SeraphimEngine::Windows::Application app;

	app.PushLayer(std::make_unique<MazeGame::Level_01>());
    //app.PushOverlay(std::make_unique<HudLayer>());
	
	app.Run();


    return 0;

}

