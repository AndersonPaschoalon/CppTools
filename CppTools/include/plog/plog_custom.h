#ifndef __PLOG_CUSTOM_H__
#define __PLOG_CUSTOM_H__ 1

#include "../plog/Log.h"
#include "../plog/Initializers/RollingFileInitializer.h"
#include "../plog/Appenders/ColorConsoleAppender.h"
#include "../plog/Formatters/MessageOnlyFormatter.h"


/// @brief Initialize plog with a rolling file appender (TxtFormatter) plus a
/// colored console appender (message only).
/// The appenders are function-local statics: only the FIRST call attaches
/// them (and so chooses the file); later calls only change the severity, so
/// messages are never written twice.
/// @return 0 (always succeeds).
int inline plog_easy_init(plog::Severity logLevel, const char* logFile,  size_t maxFileSize = 800000, int maxFiles = 5)
{
    static plog::RollingFileAppender<plog::TxtFormatter> fileAppender(logFile, maxFileSize, maxFiles);
    static  plog:: ColorConsoleAppender<plog::MessageOnlyFormatter> consoleAppender;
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

#ifndef FLAG_PLOG_DEBUG

#define _PLOG_NONE      PLOG_NONE  
#define _PLOG_FATAL     PLOG_NONE 
#define _PLOG_ERROR     PLOG_NONE 
#define _PLOG_WARN      PLOG_NONE  
#define _PLOG_INFO      PLOG_NONE  
#define _PLOG_DEBUG     PLOG_NONE 
#define _PLOG_VERBOSE   PLOG_NONE 


#else

#define _PLOG_NONE PLOG_NONE  << "[" << __FILE__ << "] "
#define _PLOG_FATAL PLOG_NONE  << "[" << __FILE__ << "] "
#define _PLOG_ERROR PLOG_NONE  << "[" << __FILE__ << "] "
#define _PLOG_WARN PLOG_NONE  << "[" << __FILE__ << "] "
#define _PLOG_INFO PLOG_NONE  << "[" << __FILE__ << "] "
#define _PLOG_DEBUG PLOG_NONE  << "[" << __FILE__ << "] "
#define _PLOG_VERBOSE PLOG_NONE  << "[" << __FILE__ << "] "

#endif

#endif // __PLOG_CUSTOM_H__
