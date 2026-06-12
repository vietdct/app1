#include "FirmwareQueue.h"
#include "PrinterManager.h"
#include "FirmwareManager.h"
#include "Controller/EventWrappers/DefinedEvent.h"
#include "core/EventBus.h"

using namespace PrinterHub::Core;

FirmwareQueue::FirmwareQueue(const std::shared_ptr<PrinterManager>& printerMng,
	const std::shared_ptr<FirmwareManager>& firmwareManager)
		: m_printerManager(printerMng), m_firmwareManager(firmwareManager) , m_isProcessing(false)
{
}

void FirmwareQueue::enqueueUpgrade(const std::string& printerId, const std::string& firmware)
{
	std::scoped_lock lock(m_mutex);
	m_upgradeQueue.push({ printerId, firmware });
	EventBus::Get().Publish<FirmwareQueueChangedEvent>();
	processQueue();
}

void FirmwareQueue::processQueue()
{
	if (m_isProcessing) return;
	
	AsyncTask::Run([this]()
	{
		do
		{
			auto task = DequeueTask();
			if (task.printerId.empty() || task.firmwareId.empty()) continue;
			
			auto firmware = m_firmwareManager.lock()->GetFirmwareById(task.firmwareId);
			auto printer = m_printerManager.lock()->GetPrinterById(task.printerId);
			if (firmware == nullptr || printer == nullptr)
			{
				continue;
			}
			printer->UpgradeFirmware(firmware->GetId());
			AsyncTask::WaitUntil([printer]() { return printer->HandleTransition(); });
		}
		while (NumberOfTask() > 0);
		m_isProcessing = false;
	});
}

UpgradeTask FirmwareQueue::DequeueTask()
{
	UpgradeTask task;
	std::scoped_lock lock(m_mutex);
	if (m_upgradeQueue.empty()) return task;
	task = m_upgradeQueue.front();
	m_upgradeQueue.pop();
	return task;
}

size_t FirmwareQueue::NumberOfTask()
{
	std::scoped_lock lock(m_mutex);
	return m_upgradeQueue.size();
}

//FirmwarePackage FirmwareQueue::Dequeue()
//{
//    auto front = m_firmwareQueue.front();
//    m_firmwareQueue.pop();
//    return front;   
//}
//
//FirmwarePackage FirmwareQueue::Peek()
//{
//    return m_firmwareQueue.front();  
//}
