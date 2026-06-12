//
// pch.h
//

#pragma once

#ifdef _WIN32
    #pragma comment(lib, "User32.lib")
    #pragma comment(lib, "Shlwapi.lib")
    #pragma comment(lib, "Ole32.lib")
#endif

#include "gtest/gtest.h"