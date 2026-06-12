#pragma once
#include "domain/IBaseEntity.h"
#include "domain/Enum/PrinterStatus.h"
#include "domain/Enum/Priority.h"

namespace PrinterHub::Core
{
    class MaintenanceTicket : public IBaseEntity
    {
    public:
        MaintenanceTicket(const std::string& m_id, const std::string& m_affectedPrinterId,
                          const std::string& m_description, const std::string& m_technician,
                          const std::time_t& m_created_at, const std::time_t& m_closed_at, Priority m_priority,
                          TicketStatus m_status)
            : m_id(m_id),
              m_affectedPrinterId(m_affectedPrinterId),
              m_description(m_description),
              m_technician(m_technician),
              m_createdAt(m_created_at),
              m_closedAt(m_closed_at),
              m_priority(m_priority),
              m_status(m_status)
        {
        }

    private:
        std::string m_id;
        std::string m_affectedPrinterId;
        std::string m_description;
        std::string m_technician;
        std::time_t m_createdAt;
        std::time_t m_closedAt;
        Priority m_priority;
        TicketStatus m_status;

    public:
        void Close();
        std::string GetId() const { return m_id; }
        void setId(const std::string& id) { m_id = id; }

        const std::string& getDescription() const { return m_description; }
        void setDescription(const std::string& description) { m_description = description; }

        const std::string& getAffectedPrinterId() const { return m_affectedPrinterId; }
        void setAffectedPrinterId(const std::string& affectedPrinterId) { m_description = affectedPrinterId; }

        const std::string& getTechnician() const { return m_technician; }
        void setTechnician(const std::string& technician) { m_technician = technician; }

        std::time_t getCreatedAt() const { return m_createdAt; }
        void setCreatedAt(std::time_t createdAt) { m_createdAt = createdAt; }

        std::time_t getClosedAt() const { return m_closedAt; }
        void setClosedAt(std::time_t closedAt) { m_closedAt = closedAt; }

        Priority getPriority() const { return m_priority; }
        std::string GetPriorityString() const { return priority_to_string(m_priority); }
        void setPriority(Priority priority) { m_priority = priority; }

        TicketStatus getStatus() const { return m_status; }
        std::string GetTicketStatusString() const { return ticket_status_to_string(m_status); }
        void setStatus(TicketStatus status) { m_status = status; }

        static std::shared_ptr<MaintenanceTicket> Create(const std::string& affectedPrinterId,
                                                         const std::string& description, const std::string& technician,
                                                         Priority priority);
        static std::shared_ptr<MaintenanceTicket> Restore(const std::string& id, const std::string& affectedPrinterId,
                                                          const std::string& description, const std::string& technician,
                                                          const std::time_t& createdAt, const std::time_t& closedAt,
                                                          Priority priority, TicketStatus status);
    };
}
