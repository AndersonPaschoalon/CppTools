// Tutorial: logging (plog, initialized with plog_easy_init).
#include <iostream>

#include "cpptools.h"

int main()
{
    // One call sets up two outputs: a rolling log file (full format: date,
    // severity, thread, function@line, message) and the console (message
    // only, colored by severity). Messages below the severity are dropped.
    OSUtils::deleteFileIfExists("tutorial.log");  // start this run with an empty log
    plog_easy_init(plog::info, "tutorial.log");

    PLOGI << "capture opened, " << 1200 << " packets";   // written
    PLOGW << "3 packets without a TCP header were skipped";
    PLOGD << "not written: debug is below info";

    // The severity can be changed at any moment (later calls of
    // plog_easy_init only change the severity; the file stays the same).
    plog_easy_init(plog::debug, "tutorial.log");
    PLOGD << "now debug messages are written too";

    // Conditional logging.
    int ignored = 0;
    PLOGW_IF(ignored > 0) << "not written: the condition is false";

    std::cout << "see tutorial.log\n";
    return 0;
}
