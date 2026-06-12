#pragma once
#include "EventBus.h"
#include "Controller/Business/PrinterManager.h"
#include "Controller/Business/TicketService.h"
#include "Controller/Commands/UndoRedoManager.h"
#include "Controller/EventWrappers/DefinedEvent.h"
#include <Controller/Business/FirmwareManager.h>

namespace PrinterHub::Core
{
    class PrinterHubContext
    {
    public:
        std::shared_ptr<PrinterManager> printer_manager() const
        {
            return m_printerManager;
        }

        UndoRedoManager& undo_redo_manager()
        {
            return m_undoRedoManager;
        }

        std::shared_ptr<TicketService> ticket_service() const
        {
            return m_ticketService;
        }


        std::shared_ptr<FirmwareManager> firmware_manager() const
        {
            return m_firmwareManager;
        }
        
        BrandManager& brand_manager()
        {
            return m_brandManager;
        }

		FirmwareQueue& firmware_queue()
		{
			return *m_firmwareQueue;
		}
        void OnPrinterInitialized(const std::function<void()>& callback);
        void ImportPrinter(const std::string& path) const;
        void ImportFirmwareHistory(const std::string& path) const;
        void ExportPrinter(const std::string& path) const;
        void ExportFirmwareHistory(const std::string& path) const;
        bool Empty();

    private:
        EventBus::Receiver m_eventReceiver;
        BrandManager m_brandManager;
        UndoRedoManager m_undoRedoManager;
        std::shared_ptr < TicketService> m_ticketService;
        std::shared_ptr<PrinterManager> m_printerManager;
        std::shared_ptr<FirmwareManager> m_firmwareManager;
		FirmwareQueue* m_firmwareQueue;
        EventBus::Receiver m_receiver;
        std::function<void()> m_onPrinterInitializedCallback;
        bool m_isInitialized = false;

        void OnPrinterLoadSuccess(const PrinterLoadSuccessEvent& evt);

    public:
        PrinterHubContext();
        void Initialize();
        
        ~PrinterHubContext();
    };
}
