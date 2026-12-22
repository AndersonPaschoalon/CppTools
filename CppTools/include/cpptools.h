#ifndef __CPP_TOOLS_H__
#define __CPP_TOOLS_H__ 1

//
// My Implementations
//

#include "utils/StringUtils.h"
#include "utils/VectorUtils.h"
#include "utils/OSUtils.h"
#include "console/Console.h"
#include "csv/CsvParser.h"
#include "thread/TSQueue.h"


//
// Rapidxml: header-only XML parser (DOM), printer and file loader
//

#include "rapidxml/rapidxml.hpp"
#include "rapidxml/rapidxml_iterators.hpp"
#include "rapidxml/rapidxml_print.hpp"
#include "rapidxml/rapidxml_utils.hpp"

//
// Plog log framework
//

// plog_custom.h first: it defines PLOG_CAPTURE_FILE before plog/Log.h.
#include "plog/plog_custom.h"
#include "plog/Log.h"
#include "plog/Initializers/RollingFileInitializer.h"


//
// Wild log framework
//

//#include "wild/Logging.h"

//
// TLog stands for Trivial Logger
//
// #include "tlog/tlog.h"
// using namespace TLog;


#endif // __CPP_TOOLS_H__