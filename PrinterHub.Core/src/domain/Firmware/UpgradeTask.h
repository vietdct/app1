#pragma once

#pragma once
#include <string>

namespace PrinterHub::Core
{
	struct UpgradeTask {
		std::string printerId;
		std::string firmwareId;
	};
}
