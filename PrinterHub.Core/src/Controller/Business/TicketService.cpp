#include "TicketService.h"
#include "core/EventBus.h"
#include <Controller/EventWrappers/DefinedEvent.h>

using namespace PrinterHub::Core;

bool  TicketService::CreateTicket(const std::shared_ptr<MaintenanceTicket>& ticket)
{
    std::scoped_lock lock(m_mutex);
    if (ticket == nullptr)
    {
        return false;
    }
	m_tickets.Add(ticket);
    return true;
}

void  TicketService::CloseTicket(const std::string& ticketId)
{
	GetTicket(ticketId)->Close();
}

std::shared_ptr<MaintenanceTicket> TicketService::GetTicket(const std::string& id) const
{
    return m_tickets.FindById(id);
}

std::vector<std::shared_ptr<MaintenanceTicket>> TicketService::SearchTickets(std::function<bool(const MaintenanceTicket&)>& predicate)
{
   std::vector<std::shared_ptr<MaintenanceTicket>> result;
   for (const auto& ticket : m_tickets.GetAll())
   {
       if (predicate(*ticket))
       {
           result.push_back(ticket);
       }
   }
   return result;
}

std::vector<std::shared_ptr<MaintenanceTicket>> TicketService::SortTickets(
    std::function<bool(const MaintenanceTicket&, const MaintenanceTicket&)>& comparator)
{
    std::vector<std::shared_ptr<MaintenanceTicket>> result = m_tickets.GetAll();
    std::ranges::sort(result, [&comparator](const std::shared_ptr<MaintenanceTicket>& a, const std::shared_ptr<MaintenanceTicket>& b) {
        return comparator(*a, *b);
    });
    return result;
}

std::map< TicketStatus, int>  TicketService::GetStatistics() const
{
    std::map< TicketStatus, int> stats;
    for (const auto& ticket : m_tickets.GetAll())
    {
        stats[ticket->getStatus()]++;
    }
    return stats;
}

TicketService& TicketService::operator=(const TicketService& other) {
    if (this == &other) return *this;
    this->m_tickets = other.m_tickets;
    return *this;
}

const std::vector<std::shared_ptr<MaintenanceTicket>>& TicketService::GetAllTicket() const
{
    return m_tickets.GetAll();
}

void TicketService::ReplaceAll(std::vector<std::shared_ptr<MaintenanceTicket>>&& vector)
{
    m_tickets.ReplaceAll(std::move(vector));
    EventBus::Get().Publish<TicketServiceHasApplyChanged>();
}

size_t TicketService::GetTicketCount() const
{
    return m_tickets.Size();
}

std::shared_ptr<MaintenanceTicket> TicketService::GetAt(size_t index) const
{
    //std::scoped_lock lock(m_mutex);

    //if (IsFiltering())
    //{
    //    if (index >= m_firmwareFilterCaches.size())
    //    {
    //        return nullptr;
    //    }
    //    return m_firmwareFilterCaches[index];
    //}
    return m_tickets.GetAt(index);
}