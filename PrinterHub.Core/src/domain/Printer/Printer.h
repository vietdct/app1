#pragma once

#include <iostream>
#include "core_pch.h"
#include "domain/Enum/Brand.h"
#include "domain/Enum/PrinterStatus.h"
#include "domain/Firmware/FirmwarePackage.h"
#include "SortByPurchaseDate.h"
#include "SortByStatus.h"
#include "SortByModelName.h"
#include "SortByWarranty.h"
#include "SortByBrandName.h"
#include "domain/IBaseEntity.h"
#include "StateHandle/IPrinterStateState.h"

namespace PrinterHub :: Core
{
    struct PrinterUpdateInformation;
    
    class Printer : public IBaseEntity
    {
    private:
        std::vector<std::string> m_firmwareHistory; 
        std::string m_id;
        std::string m_model;
        std::time_t m_purchaseDate;
        int m_warrantyPeriod; // in months
        BrandName m_brand;
        Status m_status;
        IPrinterStateState* m_state;
        Printer( std::string id,const  std::string& model, const BrandName& brand, std::time_t purchaseDate, int warrantyPeriod, Status status, std::vector<std::string>&& firmwareHistory = {});
    public:
        ~Printer() override;
        void PopulateFirmwareLogs( std::vector<std::shared_ptr<FirmwarePackage>>&& vector);
        std::string GetFirmwareHistory()const;
        void UpdateInfo(const PrinterUpdateInformation& newInformation);
        bool HandleTransition() const;
        void UpgradeFirmware(const std::string& firmwareId);
        bool IsValid() const;
        Printer(const Printer& other) = default;
        Printer& operator=(const Printer& other) = default;

        static std::shared_ptr<Printer> Create(const std::string& model, BrandName brand, int warrantyPeriod);
        static std::shared_ptr<Printer> Restore(const std::string& id,const std::string& model, BrandName brand, const std::time_t &purchaseDate, int warrantyPeriod, Status status,
            std::vector<std::string>&& firmwareHistory= {});

        std::string GetId() const override;
        std::string GetModel() const { return m_model; }
        BrandName GetBrand() const { return m_brand; }
        const std::time_t& GetPurchaseDate() const { return m_purchaseDate; }
        int GetWarranty() const { return m_warrantyPeriod; }
        Status GetStatus() const { return m_status; }
        const std::vector<std::string>& getFirmwareHistoryVector() const
        {
            return m_firmwareHistory;
        }
        std::string GetStatusString() const;

        bool UpdateStatus(Status newStatus);
        void SoftDelete();
        
        void SetState(IPrinterStateState* state);

        // operator == and operator < to find and sort printer by id
        bool operator==(const Printer& other) const;
        bool operator<(const Printer& other) const;
    };
}

