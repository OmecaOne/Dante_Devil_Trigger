#pragma once

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>

#include <filesystem>

namespace logger = SKSE::log;
using namespace std::literals;

// The runtimes this DLL was built for (CMakeLists.txt, DANTE_RUNTIME), logged at load.
#ifndef DANTE_RUNTIME_NAME
#	define DANTE_RUNTIME_NAME "unknown"
#endif
