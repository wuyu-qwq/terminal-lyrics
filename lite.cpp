#include "main.hpp"
#include "websocket.hpp"

int main(int argc, char *argv[]) {
	#if defined (_WIN32)

		SetConsoleOutputCP(65001);
		int argcW;

		LPWSTR* argvW = CommandLineToArgvW(GetCommandLineW(), &argcW);
		if (argcW <= 1) {
			std::cout << "Please input the ttml file path in argument!";
			return -1;
		}

		std::atomic_bool playing{false};
		WebSocketServer ws(8080);
		ws.onMessage([&playing](const std::string& message) {
			if (message == "play") playing = true;
		});
		if (!ws.start()) return -1;
		system("start player.html");
		std::cout << "wait for browser play music..." << std::endl;
		while (!playing.load()) Sleep(500);
		launch(argvW[1]);
		ws.stop();

	#elif defined (__linux__)

		if (argc <= 1) {
			std::cout << "Please input the ttml file path in argument!";
			return -1;
		}

		launch(argv[1]);

	#endif
}