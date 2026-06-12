#include "pch.h"
#include "PrinterPersistenceStrategy.h"

#include "Common/Common.h"

PrinterHub::App::PrinterPersistenceStrategy::PrinterPersistenceStrategy()
{
}

void PrinterHub::App::PrinterPersistenceStrategy::Save(CArchive& ar,
    const std::shared_ptr<Core::PrinterHubContext>& ctx)
{
    ar << GetName();
    LOG_DEBUG("Writing Printer Strategy Marker: " << Common::ToStdString(GetName()));
    
    auto printerMng = ctx->printer_manager();
    size_t count = printerMng->GetAllPrinters().size();
    ar << count;
    LOG_DEBUG("Writing Printer count: " << count);
    
    for (const auto& printer : printerMng->GetAllPrinters())
    {
        std::string id = printer->GetId();
        std::string model = printer->GetModel();
        std::string brand = printer->GetBrand();
        std::time_t purchaseDate = printer->GetPurchaseDate();
        int warranty = printer->GetWarranty();
        std::string status = printer->GetStatusString();
        std::string history = printer->GetFirmwareHistory();
        
        ar << Common::ToCString(id);
        ar << Common::ToCString(model);
        ar << Common::ToCString(brand);
        ar << purchaseDate;
        ar << warranty;
        ar << Common::ToCString(status);
        ar << Common::ToCString(history);
        
        LOG_DEBUG("Writing Printer - ID: " << id
                  << ", Model: " << model
                  << ", Brand: " << brand
                  << ", PurchaseDate: " << purchaseDate
                  << ", Warranty: " << warranty
                  << ", Status: " << status
                  << ", History: " << history);
    }
}

std::vector<std::string> PrinterHub::App::PrinterPersistenceStrategy::ConvertHistory(const CString& history) const
{
    std::vector<std::string> result;
    std::string strHistory =(Common::ToStdString(history)); 
    std::string_view sv(strHistory);
    size_t start = 0;
    size_t end = sv.find('|');

    while (end != std::string_view::npos) {
        std::string_view col(sv.substr(start, end - start));
        if (!col.empty())
        {
            result.emplace_back(col);
        }
        start = end + 1;
        end = sv.find('|', start);
    }
    
    result.emplace_back(sv.substr(start));
    
    return result;
}

void PrinterHub::App::PrinterPersistenceStrategy::Load(CArchive& ar,
                                                       const std::shared_ptr<Core::PrinterHubContext>& ctx, const int& dataVersion)
{
    if (!IsAvailable(dataVersion)) return;
    auto printerMng = ctx->printer_manager();
    CString marker;
    ar >> marker;
    LOG_DEBUG("Reading Printer Strategy Marker: " << Common::ToStdString(marker));
    if (marker != GetName())
    {
        throw std::runtime_error("Invalid printer data file");
    }
    size_t count;
    ar >> count;
    LOG_DEBUG("Reading Printer count: " << count);
    
    std::vector<std::shared_ptr<Core::Printer>> printers;
    
    for (size_t i = 0; i < count; ++i)
    {
        CString id, model, brandStr, statusStr, firmwareHistory;
        std::time_t purchaseDate;
        int warranty;
        ar >> id;
        ar >> model;
        ar >> brandStr;
        ar >> purchaseDate;
        ar >> warranty;
        ar >> statusStr;
        ar >> firmwareHistory;
        
        std::string idStr = std::string(CT2A(id));
        std::string modelStr = std::string(CT2A(model));
        std::string brandNameStr = Common::ToStdString(brandStr);
        std::string statusNameStr = Common::ToStdString(statusStr);
        std::string historyStr = Common::ToStdString(firmwareHistory);
        
        LOG_DEBUG("Reading Printer - ID: " << idStr
                  << ", Model: " << modelStr
                  << ", Brand: " << brandNameStr
                  << ", PurchaseDate: " << purchaseDate
                  << ", Warranty: " << warranty
                  << ", Status: " << statusNameStr
                  << ", History: " << historyStr);
        
        std::vector<std::string> history = ConvertHistory(firmwareHistory);
        
        auto printer = Core::Printer::Restore(
            idStr,
            modelStr,
            brandNameStr,
            purchaseDate,
            warranty,
            Core::str_to_status(statusNameStr),
            std::move(history)
        );
        
        printers.push_back(printer);
    }
    
    printerMng->ReplaceAll(std::move(printers));
}

CString PrinterHub::App::PrinterPersistenceStrategy::GetName() const
{
    return _T("PRINTER");
}

bool PrinterHub::App::PrinterPersistenceStrategy::IsAvailable(const int& currentDataVer) const
{
    return currentDataVer >= 1;
}
