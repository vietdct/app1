#include "pch.h"
#include "PrinterDataSerializer.h"

#include "BrandPersistenceStrategy.h"
#include "FirmwarePersistenceStrategy.h"
#include "PrinterPersistenceStrategy.h"
#include "TicketPersistenceStrategy.h"
#include "Common/AppConfig.h"
#include "Common/Common.h"
#include "core/PrinterHubContext.h"

namespace PrinterHub::App
{
    IMPLEMENT_SERIAL(PrinterHubSerializer, CObject, 1)

    PrinterHubSerializer::PrinterHubSerializer()
        : m_context(nullptr)
    {
    }

    PrinterHubSerializer::PrinterHubSerializer(const std::shared_ptr<PrinterHub::Core::PrinterHubContext>& ctx,
                                               const int& data_version)
        : m_data_version(data_version), m_context(ctx)
    {
        m_persistence.push_back(std::make_unique<PrinterPersistenceStrategy>());
        m_persistence.push_back(std::make_unique<FirmwarePersistenceStrategy>());
        m_persistence.push_back(std::make_unique<TicketPersistenceStrategy>());
        m_persistence.push_back(std::make_unique<BrandPersistenceStrategy>());
    }

    void PrinterHubSerializer::Serialize(CArchive& ar)
    {
        try
        {
            CObject::Serialize(ar);
            LOG_INFO("Serializing printer data.");
            if (ar.IsStoring())
            {
                ar << AppConfig::DATA_VERSION;
                LOG_DEBUG("Writing Data Version: " << AppConfig::DATA_VERSION);
                for (const auto& element : m_persistence)
                {
                    element->Save(ar, m_context);
                }
            }
            else
            {
                LOG_DEBUG("Reading Data Version: " << m_data_version);
                for (const auto& element : m_persistence)
                {
                    element->Load(ar, m_context, m_data_version);
                }
                EventBus::Get().Publish<PrinterManagerHasApplyChanged>();
            }
        }
        catch (const std::exception& ex)
        {
            AfxMessageBox(_T("Failed to load data: ") + Common::ToCString(ex.what()), MB_ICONERROR);
            LOG_ERROR("Failed to load data: " << ex.what());
        }
        
    }
}
