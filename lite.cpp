#include "main.hpp"
#include "websocket.hpp"
#include <charconv>

int main(int argc, char *argv[]) {
	#if defined (_WIN32)

		SetConsoleOutputCP(65001);
		int argcW;

		LPWSTR* argvW = CommandLineToArgvW(GetCommandLineW(), &argcW);
		if (argcW <= 1) {
			std::cout << "Please input the ttml file path in argument!";
			return -1;
		}

		std::vector<Para> lyrics;
		if (parseLyrics(argvW[1], lyrics) != 0) return -1;
		if (lyrics.empty()) return 0;

		std::atomic_bool playing{false};
		std::atomic<unsigned int> playbackPosition{0};
		WebSocketServer ws(8080);
		ws.onMessage([&playing, &playbackPosition](const std::string& message) {
			if (message == "play") {
				playing = true;
			} else if (message.compare(0, 9, "position:") == 0) {
				unsigned int position;
				const char* begin = message.data() + 9;
				const char* end = message.data() + message.size();
				auto result = std::from_chars(begin, end, position);
				if (result.ec == std::errc{} && result.ptr == end)
					playbackPosition = position;
			}
		});
		if (!ws.start()) return -1;
		system("start player.html");
		std::cout << "wait for browser play music..." << std::endl;
		while (!playing.load()) Sleep(500);
		playLyrics(lyrics, &playbackPosition);
		ws.stop();

	#elif defined (__linux__)

		if (argc <= 1) {
			std::cout << "Please input the ttml file path in argument!";
			return -1;
		}

		launch(argv[1]);

	#endif
}