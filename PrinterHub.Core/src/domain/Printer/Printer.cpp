#include "Printer.h"

#include "Controller/Commands/UpdatePrinterCommand.h"
#include "Controller/EventWrappers/DefinedEvent.h"
#include "core/EventBus.h"
#include "core/Utils.h"
#include "StateHandle/InServiceState.h"

using namespace PrinterHub::Core;
Printer::Printer( std::string id,const std::string& model, const BrandName& brand, std::time_t purchaseDate, int warrantyPeriod, Status status , std::vector<std::string>&& firmwareHistory)
	: m_firmwareHistory(std::move(firmwareHistory)), m_id(std::move(id)), m_model(model), m_purchaseDate(purchaseDate), m_warrantyPeriod(warrantyPeriod), m_brand(brand) , m_status(status)
{
	
}

Printer::~Printer()
{
	delete m_state;
}

void Printer::PopulateFirmwareLogs( std::vector<std::shared_ptr<FirmwarePackage>>&& vector)
{
	//m_firmwareHistory = std::move(vector);
}

std::string Printer::GetFirmwareHistory() const
{
	// join | between firmwareId from m_firmwareHistory
	std::string firmwareIdStr;
	for ( auto firmware : m_firmwareHistory) {
		//trim all space in firmware
		std::erase(firmware, ' ');
		if (firmware.empty()) {
			continue;
		}
		firmwareIdStr += firmware + "|";
	}
	if (!firmwareIdStr.empty()) {
		firmwareIdStr.pop_back(); // remove last |	
	}
	return firmwareIdStr;
}

void Printer::UpdateInfo(const PrinterUpdateInformation& newInformation)
{
	this->m_brand = newInformation.brandName;
	this->m_model = newInformation.modelName;
	this->m_warrantyPeriod = newInformation.warrantyPeriod;
	this->m_status = newInformation.pStatus;
	EventBus::Get().Publish(PrinterChangedEvent{.result = true,.printerId = this->GetId(), .message = "" });
}

bool Printer::HandleTransition() const
{
	if (m_state != nullptr)
	{
		return m_state->HandleTransition();
	}
	return true;
}

void Printer::UpgradeFirmware(const std::string& firmwareId)
{
	m_firmwareHistory.push_back(firmwareId);
	SetState(new InServiceState(this));
    EventBus::Get().Publish<UnSaveChangedEvent>();
	EventBus::Get().Publish(PrinterChangedEvent{.result = true,.printerId = this->GetId(), .message = "" });
}

bool Printer::IsValid() const
{
	return m_status != Status::RETIRED;
}

std::shared_ptr<Printer> Printer::Create(const std::string& model, BrandName brand, int warrantyPeriod)
{
	if (model.empty() || warrantyPeriod < 0) {
		return nullptr;
	}
	return std::shared_ptr<Printer>(new Printer(
		Utils::GenerateUniqueId(),
		model,
		brand,
		std::time(nullptr),
		warrantyPeriod,
		Status::ACTIVE
	));
}

std::shared_ptr<Printer> Printer::Restore(const std::string& id,const std::string& model, BrandName brand,
	const std::time_t& purchaseDate, int warrantyPeriod, Status status,
	std::vector<std::string>&& firmwareHistory)
{
	return std::shared_ptr<Printer>(new Printer(
		id, model, brand, purchaseDate, warrantyPeriod, status, std::move(firmwareHistory)
	));
}

std::string Printer::GetId() const
{
	return m_id;
}

std::string Printer::GetStatusString() const
{
	return status_to_string(m_status);
}

bool Printer::UpdateStatus(Status newStatus)
{
	if (m_status == Status::ACTIVE && newStatus != Status::IN_SERVICE)
		return false;

	m_status = newStatus;
	EventBus::Get().Publish(PrinterChangedEvent{.result = true,.printerId = this->GetId(), .message = "" });
	return true;
}

void Printer::SoftDelete()
{
	m_status = Status::RETIRED;
}

void Printer::SetState(IPrinterStateState* state)
{
	delete m_state;
	m_state = state;
}

bool Printer::operator==(const Printer& other) const
{
	bool isModelEqual = Utils::IsEqualIgnoreCase( m_model, other.m_model);
	bool isBrandEqual = m_brand == other.m_brand;
	return isModelEqual && isBrandEqual;
}

bool Printer::operator<(const Printer& other) const
{
	bool isStatusLess = m_status < other.m_status;
	return isStatusLess;
}
