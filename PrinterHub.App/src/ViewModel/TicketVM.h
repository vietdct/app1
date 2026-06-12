#pragma once
#include "pch.h"
#include "Common/Common.h"
#include "domain/Ticket/MaintenanceTicket.h"

namespace PrinterHub::App
{
	struct TicketVM
	{
		CString id;
		CString description;
		CString affectedPrinterId;
		CString printerName;
		CString technician;
		CString createdAt;
		CString closedAt;
		CString priority;
		CString status;

		TicketVM() = default;

		TicketVM(const PrinterHub::Core::MaintenanceTicket& ticket)
		{
			using namespace PrinterHub::Core;
			id = Common::ToCString(ticket.GetId());
			affectedPrinterId = Common::ToCString(ticket.getAffectedPrinterId());
			description = Common::ToCString(ticket.getDescription());
			technician = Common::ToCString(ticket.getTechnician());
			createdAt = Common::ToCString(ticket.getCreatedAt());
			closedAt = Common::ToCString(ticket.getClosedAt());
			priority = Common::ToCString(priority_to_string(ticket.getPriority()));
			status = Common::ToCString(ticket_status_to_string(ticket.getStatus()));
		}

	};
}

