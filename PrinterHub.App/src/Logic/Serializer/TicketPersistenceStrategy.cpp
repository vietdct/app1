#include "pch.h"
#include "TicketPersistenceStrategy.h"
#include "Common/Common.h"

PrinterHub::App::TicketPersistenceStrategy::TicketPersistenceStrategy()
{
}

void PrinterHub::App::TicketPersistenceStrategy::Save(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx)
{
    ar << GetName();
    LOG_DEBUG("Writing Ticket Strategy Marker: " << Common::ToStdString(GetName()));

    std::vector<std::shared_ptr<PrinterHub::Core::MaintenanceTicket>> items;
	// add fake data to items
	items.push_back(std::make_shared<Core::MaintenanceTicket>("TICKET-001", "{4734D55C-29C7-42B3-9EA1-F244788E2F73}", "Printer not working", "John Doe", std::time(nullptr), 0, Core::Priority::HIGH, Core::TicketStatus::ACTIVE));
	items.push_back(std::make_shared<Core::MaintenanceTicket>("TICKET-002", "{38B807B7-B438-4AB2-9754-1A41771AA038}", "Paper jam", "Jane Smith", std::time(nullptr), 0, Core::Priority::MEDIUM, Core::TicketStatus::ACTIVE));
	items.push_back(std::make_shared<Core::MaintenanceTicket>("TICKET-003", "{21117676-10C1-4ED3-9F8B-303759633FB9}", "Ink cartridge empty", "Bob Johnson", std::time(nullptr), 0, Core::Priority::LOW, Core::TicketStatus::ACTIVE));
	items.push_back(std::make_shared<Core::MaintenanceTicket>("TICKET-004", "{F7DC91E8-3254-4A88-A56F-7A3829530925}", "Printer overheating", "Alice Brown", std::time(nullptr), 0, Core::Priority::CRITICAL, Core::TicketStatus::ACTIVE));
    
    
    auto ticketsv = ctx->ticket_service();
    size_t count = ticketsv->GetAllTicket().size();
    ar << count;
    LOG_DEBUG("Writing Ticket count: " << count);
    
    for (const auto& ticket : ticketsv->GetAllTicket())
    {
        std::string id = ticket->GetId();
        ar << Common::ToCString(ticket->getAffectedPrinterId());
        std::string desc = ticket->getDescription();
        std::string tech = ticket->getTechnician();
        std::time_t created = ticket->getCreatedAt();
        std::time_t closed = ticket->getClosedAt();
        std::string priority = ticket->GetPriorityString();
        std::string status = ticket->GetTicketStatusString();
        
        ar << Common::ToCString(id);
        ar << Common::ToCString(desc);
        ar << Common::ToCString(tech);
		ar << created;
		ar << closed;
        ar << Common::ToCString(priority);
        ar << Common::ToCString(status);    
        
        LOG_DEBUG("Writing Ticket - ID: " << id
                  << ", Description: " << desc
                  << ", Technician: " << tech
                  << ", CreatedAt: " << created
                  << ", ClosedAt: " << closed
                  << ", Priority: " << priority
                  << ", Status: " << status);
    }
}

void PrinterHub::App::TicketPersistenceStrategy::Load(CArchive& ar, const std::shared_ptr<Core::PrinterHubContext>& ctx, const int& dataVersion)
{
    if (!IsAvailable(dataVersion)) return;
    auto ticketsv = ctx->ticket_service();
    CString marker;
    ar >> marker;
    LOG_DEBUG("Reading Ticket Strategy Marker: " << Common::ToStdString(marker));
    if (marker != GetName())
    {
        throw std::runtime_error("Invalid ticket data file");
    }
    size_t count;
    ar >> count;
    LOG_DEBUG("Reading Ticket count: " << count);

    std::vector<std::shared_ptr<Core::MaintenanceTicket>> tickets;

    for (size_t i = 0; i < count; ++i)
    {
        CString id, printerId, description, technician, priorityStr, statusStr;
        std::time_t creaatedAt, closedAt;

        ar >> id;
		ar >> printerId;
        ar >> description;
        ar >> technician;
        ar >> creaatedAt;
        ar >> closedAt;
        ar >> priorityStr;
        ar >> statusStr;

        std::string idStr = std::string(CT2A(id));
        std::string printerIdStr = Common::ToStdString(printerId);
        std::string descStr = std::string(CT2A(description));
        std::string techStr = std::string(CT2A(technician));
        std::string priorityNameStr = Common::ToStdString(priorityStr);
        std::string statusNameStr = Common::ToStdString(statusStr);

        LOG_DEBUG("Reading Ticket - ID: " << idStr
                  << ", Description: " << descStr
                  << ", Technician: " << techStr
                  << ", CreatedAt: " << creaatedAt
                  << ", ClosedAt: " << closedAt
                  << ", Priority: " << priorityNameStr
                  << ", Status: " << statusNameStr);

        auto ticket = Core::MaintenanceTicket::Restore(
            idStr,
            printerIdStr,
            descStr,
            techStr,
            creaatedAt,
            closedAt,
            Core::str_to_priority(priorityNameStr),
            Core::str_to_ticket_status(statusNameStr)
        );

        tickets.push_back(ticket);
    }

    ticketsv->ReplaceAll(std::move(tickets));
}

CString PrinterHub::App::TicketPersistenceStrategy::GetName() const
{
    return _T("TICKET");
}

bool PrinterHub::App::TicketPersistenceStrategy::IsAvailable(const int& currentDataVer) const
{
    return currentDataVer >= 3; 
}
