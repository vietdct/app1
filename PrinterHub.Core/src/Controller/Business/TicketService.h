#pragma once
#include <functional>

#include "core_pch.h"
#include "core/Repository.h"
#include "domain/Ticket/MaintenanceTicket.h"

namespace PrinterHub::Core
{
    class TicketService 
    {
    private:
        Repository<std::shared_ptr<MaintenanceTicket>> m_tickets;
        mutable std::mutex m_mutex;
    public:
        bool CreateTicket(const std::shared_ptr<MaintenanceTicket>& ticket);
        void CloseTicket(const std::string& ticketId);
        std::shared_ptr<MaintenanceTicket> GetTicket(const std::string &id) const;
        std::vector<std::shared_ptr<MaintenanceTicket>> SearchTickets(std::function<bool(const MaintenanceTicket&)>& predicate);
        std::vector<std::shared_ptr<MaintenanceTicket>> SortTickets( std::function<bool(const MaintenanceTicket&, const MaintenanceTicket&)>& comparator);
        std::map<TicketStatus, int> GetStatistics() const;
        TicketService& operator=(const TicketService& other);
        const std::vector<std::shared_ptr<MaintenanceTicket>>& GetAllTicket() const;
        void ReplaceAll(std::vector<std::shared_ptr<MaintenanceTicket>>&& vector);
        size_t GetTicketCount() const;
        std::shared_ptr<MaintenanceTicket> GetAt(size_t index) const;
    };
}
