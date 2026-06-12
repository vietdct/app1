#include "MaintenanceTicket.h"

using namespace PrinterHub::Core;
void MaintenanceTicket::Close()
{
	m_status = TicketStatus::RESOLVED;
	m_closedAt = std::time(nullptr);	
}

std::shared_ptr<MaintenanceTicket> MaintenanceTicket::Create(const std::string& affectedPrinterId,
	const std::string& description, const std::string& technician, Priority priority)
{
	time_t now = std::time(nullptr);
	return std::make_shared<MaintenanceTicket>(Utils::GenerateUniqueId() ,affectedPrinterId, description, technician, now, 0 , priority , TicketStatus::ACTIVE);
}

std::shared_ptr<MaintenanceTicket> MaintenanceTicket::Restore(const std::string& id, const std::string& affectedPrinterId, const std::string& description, const std::string& technician, const std::time_t& createdAt, const std::time_t& closedAt, Priority priority, TicketStatus status) {
	return std::make_shared<MaintenanceTicket>(id, affectedPrinterId, description, technician, createdAt, closedAt,
	                                           priority, status);
}
