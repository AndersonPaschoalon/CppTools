#ifndef __CPP_TOOLS_UNITY_H__
#define __CPP_TOOLS_UNITY_H__ 1

//
// Unity test framework (http://www.throwtheswitch.org/unity), bundled with
// CppTools. Include this header in TEST code only.
//
// It is kept out of cpptools.h on purpose: Unity defines macros with common
// names (isinf and isnan among them, see unity/unity_internals.h), which
// break std::isinf/std::isnan in any code that includes it. Application code
// includes cpptools.h; test code includes cpptools_unity.h as well.
//
// Every test program must define setUp() and tearDown() (they may be
// empty): Unity calls them around each test. Unity's optional stubs
// (UNITY_INCLUDE_SETUP_STUBS) are not enabled here, because they would be
// defined in the same file as the test's own and clash with them.
//

#include "unity/unity.h"
#include "unity/unity_internals.h"
#include "unity/unity_custom.h"

#endif // __CPP_TOOLS_UNITY_H__
