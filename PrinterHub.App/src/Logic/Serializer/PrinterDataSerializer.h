#pragma once
#include "IPersistenceStrategy.h"
#include "ui/controllers/SmartSearchController.h"

namespace PrinterHub::App
{
    class PrinterHubSerializer : public CObject
    {
        DECLARE_SERIAL(PrinterHubSerializer)

    public:
        PrinterHubSerializer();
        PrinterHubSerializer(const std::shared_ptr<PrinterHub::Core::PrinterHubContext>& ctx, const int& data_version);
        void Serialize(CArchive& ar) override;
    private:
        int m_data_version;
        std::shared_ptr<Core::PrinterHubContext> m_context;
        std::vector<std::unique_ptr<IPersistenceStrategy>> m_persistence;
    };
}
