#ifndef __PLOG_CUSTOM_H__
#define __PLOG_CUSTOM_H__ 1

// plog fills Record::getFile() only when PLOG_CAPTURE_FILE is defined before
// plog/Log.h is first included. The CMake target cpptools::cpptools defines
// it for every consumer; this define covers builds without CMake, as long as
// this header (or cpptools.h) comes before any other plog header.
#ifndef PLOG_CAPTURE_FILE
#define PLOG_CAPTURE_FILE
#endif

#include <cstring>
#include <iomanip>

#include "../plog/Log.h"
#include "../plog/Initializers/RollingFileInitializer.h"
#include "../plog/Appenders/ColorConsoleAppender.h"
#include "../plog/Formatters/MessageOnlyFormatter.h"

namespace plog
{
    /// @brief Like plog's TxtFormatter, but the location is the source file
    /// NAME (without its directories), the line and the function:
    ///
    ///     2026-12-22 10:34:36.681 INFO  [1274186] [main.cpp:14 main] message
    ///
    /// Without PLOG_CAPTURE_FILE the file is unknown, and the location falls
    /// back to TxtFormatter's "[function@line]".
    template<bool useUtcTime>
    class FileLineFormatterImpl
    {
    public:
        static util::nstring header()
        {
            return util::nstring();
        }

        /// @brief The file name of a path: "/src/app/main.cpp" -> "main.cpp".
        static const char* baseName(const char* path)
        {
            if (path == NULL)
            {
                return "";
            }
            const char* slash = std::strrchr(path, '/');
            const char* backslash = std::strrchr(path, '\\');
            const char* last = (slash > backslash) ? slash : backslash;
            return last ? last + 1 : path;
        }

        static util::nstring format(const Record& record)
        {
            tm t;
            useUtcTime ? util::gmtime_s(&t, &record.getTime().time) : util::localtime_s(&t, &record.getTime().time);

            util::nostringstream ss;
            ss << t.tm_year + 1900 << "-" << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_mon + 1 << PLOG_NSTR("-") << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_mday << PLOG_NSTR(" ");
            ss << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_hour << PLOG_NSTR(":") << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_min << PLOG_NSTR(":") << std::setfill(PLOG_NSTR('0')) << std::setw(2) << t.tm_sec << PLOG_NSTR(".") << std::setfill(PLOG_NSTR('0')) << std::setw(3) << static_cast<int> (record.getTime().millitm) << PLOG_NSTR(" ");
            ss << std::setfill(PLOG_NSTR(' ')) << std::setw(5) << std::left << severityToString(record.getSeverity()) << PLOG_NSTR(" ");
            ss << PLOG_NSTR("[") << record.getTid() << PLOG_NSTR("] ");
            const char* file = baseName(record.getFile());
            if (*file)
            {
                ss << PLOG_NSTR("[") << file << PLOG_NSTR(":") << record.getLine() << PLOG_NSTR(" ") << record.getFunc() << PLOG_NSTR("] ");
            }
            else
            {
                ss << PLOG_NSTR("[") << record.getFunc() << PLOG_NSTR("@") << record.getLine() << PLOG_NSTR("] ");
            }
            ss << record.getMessage() << PLOG_NSTR("\n");

            return ss.str();
        }
    };

    class FileLineFormatter : public FileLineFormatterImpl<false> {};
    class FileLineFormatterUtcTime : public FileLineFormatterImpl<true> {};
}

/// @brief Initialize plog with a rolling file appender (FileLineFormatter:
/// date, severity, thread, [file:line function], message) plus a colored
/// console appender (message only).
/// The appenders are function-local statics: only the FIRST call attaches
/// them (and so chooses the file); later calls only change the severity, so
/// messages are never written twice.
/// @param logLevel messages below this severity are discarded.
/// @param logFile path of the log file.
/// @param maxFileSize size, in bytes, at which the file is rolled over.
/// @param maxFiles number of log files kept.
/// @return 0 (always succeeds).
int inline plog_easy_init(plog::Severity logLevel, const char* logFile,  size_t maxFileSize = 800000, int maxFiles = 5)
{
    static plog::RollingFileAppender<plog::FileLineFormatter> fileAppender(logFile, maxFileSize, maxFiles);
    static plog::ColorConsoleAppender<plog::MessageOnlyFormatter> consoleAppender;
    static bool initialized = false;
    if (initialized)
    {
        plog::get()->setMaxSeverity(logLevel);
        return 0;
    }
    plog::init(logLevel, &fileAppender).addAppender(&consoleAppender);
    initialized = true;
    return 0;
}

#endif // __PLOG_CUSTOM_H__
