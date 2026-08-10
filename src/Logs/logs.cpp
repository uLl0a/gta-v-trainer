#include "logs.h"

Trainer::Logger::Logger()
{
	try {
		auto time = std::time(nullptr);
		auto tm = std::localtime(&time);

		char prefix[64] = {};
		std::snprintf(prefix, sizeof(prefix) - 1, "%s-%d-%d-%d%s",TRAINER_NAME, tm->tm_year + 1900, tm->tm_mon, tm->tm_mday, ".log");

		m_filepath.append(std::getenv("appdata"));
		m_filepath.append(TRAINER_NAME);
		m_filepath.append("GTA\\");
		m_filepath.append("Logs\\");
		if (!std::filesystem::exists(m_filepath))
			std::filesystem::create_directories(m_filepath);
		m_filepath.append(("%s.log", prefix));
	}
	catch (std::filesystem::filesystem_error const&) {

	}

	if (!AttachConsole(GetCurrentProcessId()))
		AllocConsole();

	SetConsoleTitleW((LPCWSTR)TRAINER_NAME);
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);

	m_console.open("CONOUT$");
	m_input.open("CONIN$");
	m_file.open(m_filepath, std::ios_base::out | std::ios_base::app);
}

Trainer::Logger::~Logger() noexcept
{
	FreeConsole();
}

void Trainer::Logger::Info(const char* format, ...)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE),Trainer::ConsoleForeground::YELLOW);
	std::va_list args{};
	va_start(args, format);
	Log("Info", format, args);
	va_end(args);
}

void Trainer::Logger::Error(const char* format, ...)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), Trainer::ConsoleForeground::RED);
	std::va_list args{};
	va_start(args, format);
	Log("Error", format, args);
	va_end(args);
}

void Trainer::Logger::Service(const char* format, ...)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), Trainer::ConsoleForeground::MAGENTA);
	std::va_list args{};
	va_start(args, format);
	Log("Service", format, args);
	va_end(args);
}

void Trainer::Logger::Thread(const char* format, ...)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), Trainer::ConsoleForeground::WHITE);
	std::va_list args{};
	va_start(args, format);
	Log("Thread Manager", format, args);
	va_end(args);
}

void Trainer::Logger::Hook(const char* format, ...)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), Trainer::ConsoleForeground::YELLOW);
	std::va_list args{};
	va_start(args, format);
	Log("Hook Manager", format, args);
	va_end(args);
}

void Trainer::Logger::Log(const char* type, const char* format, std::va_list args)
{
	std::lock_guard lock(m_mutex);
	auto time = std::time(nullptr);
	auto tm = std::localtime(&time);

	char prefix[64] = {};
	std::snprintf(prefix, sizeof(prefix) - 1, "[%02d:%02d:%02d] | %s | ", tm->tm_hour, tm->tm_min, tm->tm_sec, type);

	std::size_t msglength = std::vsnprintf(nullptr, 0, format, args) + 1;
	auto msgbuffer = std::make_unique<char[]>(msglength);

	std::uninitialized_fill_n(msgbuffer.get(), msglength, '\0');
	std::vsnprintf(msgbuffer.get(), msglength, format, args);

	m_file << prefix << msgbuffer.get() << std::endl;
	m_console << prefix << msgbuffer.get() << std::endl;

	m_msg.push_back(std::move(msgbuffer));
}
