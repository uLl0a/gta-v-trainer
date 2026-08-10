#pragma once
#include <iostream>
#include <ctime>
#include <mutex>
#include <vector>
#include <cstdarg>
#include <fstream>
#include <filesystem>
#include <Windows.h>

#define TRAINER_NAME "Lavian"

namespace Trainer{


	namespace ConsoleForeground
	{
		enum 
		{
			BLACK = 0,
			DARKBLUE = FOREGROUND_BLUE,
			DARKGREEN = FOREGROUND_GREEN,
			DARKCYAN = FOREGROUND_GREEN | FOREGROUND_BLUE,
			DARKRED = FOREGROUND_RED,
			DARKMAGENTA = FOREGROUND_RED | FOREGROUND_BLUE,
			DARKYELLOW = FOREGROUND_RED | FOREGROUND_GREEN,
			DARKGRAY = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
			GRAY = FOREGROUND_INTENSITY,
			BLUE = FOREGROUND_INTENSITY | FOREGROUND_BLUE,
			GREEN = FOREGROUND_INTENSITY | FOREGROUND_GREEN,
			CYAN = FOREGROUND_INTENSITY | FOREGROUND_GREEN | FOREGROUND_BLUE,
			RED = FOREGROUND_INTENSITY | FOREGROUND_RED,
			MAGENTA = FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_BLUE,
			YELLOW = FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN,
			WHITE = FOREGROUND_INTENSITY | FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE,
		};
	}


	class Logger{
		public:
			explicit Logger();
			~Logger() noexcept;

		void Info(const char* format, ...);
		void Error(const char* format, ...);
		void Service(const char* format, ...);
		void Thread(const char* format, ...);
		void Hook(const char* format, ...);
		void Log(const char* type, const char* format, std::va_list args);

		private:
			std::mutex m_mutex;
			std::vector<std::unique_ptr<char[]>> m_msg;
			std::filesystem::path m_filepath;
			std::ofstream m_file;
			std::ofstream m_console;
			std::ifstream m_input;
	};

	inline std::unique_ptr<Logger> t_log;
};
